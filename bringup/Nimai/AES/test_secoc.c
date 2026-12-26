#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "inc/secoc.h"

static void print_hex(const char *label, const uint8_t *buf, size_t len)
{
    printf("%s", label);
    for (size_t i = 0U; i < len; i++)
    {
        printf("%02x ", buf[i]);
    }
    printf("\n");
}

int main(void)
{
    /* AUTOSAR SecOC Profile 1 (24Bit-CMAC-8Bit-FV) */
    const uint8_t auth_key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t payload[SECOC_PAYLOAD_LEN] = { 0x12, 0x34, 0x56, 0x78 };
    const uint8_t canary[SECOC_PAYLOAD_LEN]  = { 0xAA, 0xAA, 0xAA, 0xAA };

    secoc_ctx_t tx, rx, rx_other_id;
    uint8_t frame_42[SECOC_FRAME_LEN];
    uint8_t frame_50[SECOC_FRAME_LEN];
    uint8_t frame_51[SECOC_FRAME_LEN];
    uint8_t frame_256[SECOC_FRAME_LEN];
    uint8_t inplace[SECOC_FRAME_LEN] = { 0x12, 0x34, 0x56, 0x78 };
    uint8_t tampered[SECOC_FRAME_LEN];
    uint8_t rx_out[SECOC_PAYLOAD_LEN];

    secoc_init(&tx, 0x123U, auth_key, 41ULL);
    secoc_init(&rx, 0x123U, auth_key, 41ULL);

    /* 1. Normal progression: FV 41 -> 42 */
    if (secoc_protect(&tx, payload, frame_42) != SECOC_OK ||
        tx.fv != 42ULL || frame_42[SECOC_FV_OFFSET] != 42U)
    {
        printf("[FAIL] SecOC normal protect\n");
        return 1;
    }
    print_hex("SecOC Frame FV=42  : ", frame_42, SECOC_FRAME_LEN);

    if (secoc_verify(&rx, frame_42, rx_out) != SECOC_OK ||
        rx.fv != 42ULL || memcmp(rx_out, payload, SECOC_PAYLOAD_LEN) != 0)
    {
        printf("[FAIL] SecOC normal verify\n");
        return 1;
    }

    /* 2. Dropped-frame recovery: TX jumps 42 -> 50 */
    tx.fv = 49ULL;
    if (secoc_protect(&tx, payload, frame_50) != SECOC_OK ||
        secoc_verify(&rx, frame_50, rx_out) != SECOC_OK ||
        rx.fv != 50ULL)
    {
        printf("[FAIL] SecOC dropped-frame recovery\n");
        return 1;
    }

    /* 3. Replay rejection & Verify-Before-Commit (full 4-byte canary check) */
    memcpy(rx_out, canary, SECOC_PAYLOAD_LEN);
    if (secoc_verify(&rx, frame_42, rx_out) != SECOC_ERR_MAC_FAILED ||
        rx.fv != 50ULL || memcmp(rx_out, canary, SECOC_PAYLOAD_LEN) != 0)
    {
        printf("[FAIL] SecOC replay rejection / verify-before-commit\n");
        return 1;
    }

    /* 4. 1-bit tamper in payload (0), MAC (4), and Trunc_FV (7) */
    if (secoc_protect(&tx, payload, frame_51) != SECOC_OK)
    {
        printf("[FAIL] SecOC protect FV=51\n");
        return 1;
    }
    const size_t flip_indices[3] = { 0U, SECOC_MAC_OFFSET, SECOC_FV_OFFSET };
    for (size_t i = 0U; i < 3U; i++)
    {
        memcpy(tampered, frame_51, SECOC_FRAME_LEN);
        tampered[flip_indices[i]] = (uint8_t)(tampered[flip_indices[i]] ^ 0x01U);
        if (secoc_verify(&rx, tampered, rx_out) != SECOC_ERR_MAC_FAILED ||
            rx.fv != 50ULL)
        {
            printf("[FAIL] SecOC tamper rejection at byte %zu\n", flip_indices[i]);
            return 1;
        }
    }

    if (secoc_verify(&rx, frame_51, rx_out) != SECOC_OK || rx.fv != 51ULL)
    {
        printf("[FAIL] SecOC valid frame after tamper rejection\n");
        return 1;
    }

    /* 5. 8-bit rollover: FV 255 -> 256 (Trunc_FV wraps 0xFF -> 0x00) */
    secoc_init(&tx, 0x123U, auth_key, 255ULL);
    secoc_init(&rx, 0x123U, auth_key, 255ULL);
    if (secoc_protect(&tx, payload, frame_256) != SECOC_OK ||
        frame_256[SECOC_FV_OFFSET] != 0x00U ||
        secoc_verify(&rx, frame_256, rx_out) != SECOC_OK ||
        rx.fv != 256ULL)
    {
        printf("[FAIL] SecOC 8-bit rollover (255 -> 256)\n");
        return 1;
    }
    print_hex("SecOC Frame FV=256 : ", frame_256, SECOC_FRAME_LEN);

    /* 6. Cross-ID spoofing: valid 0x123 frame verified under 0x124 context */
    secoc_init(&rx_other_id, 0x124U, auth_key, 255ULL);
    if (secoc_verify(&rx_other_id, frame_256, rx_out) != SECOC_ERR_MAC_FAILED ||
        rx_other_id.fv != 255ULL)
    {
        printf("[FAIL] SecOC cross-ID binding\n");
        return 1;
    }

    /* 7. In-place protect & verify (FV 256 -> 257) */
    if (secoc_protect(&tx, inplace, inplace) != SECOC_OK ||
        secoc_verify(&rx, inplace, inplace) != SECOC_OK ||
        rx.fv != 257ULL || memcmp(inplace, payload, SECOC_PAYLOAD_LEN) != 0)
    {
        printf("[FAIL] SecOC in-place protect/verify\n");
        return 1;
    }

    secoc_clear(&tx);
    secoc_clear(&rx);
    secoc_clear(&rx_other_id);

    printf("[PASS] AUTOSAR SecOC Profile 1 (normal, skip, replay, tamper, rollover, cross-ID, in-place)\n");
    return 0;
}
