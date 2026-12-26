#include "inc/cinnamon.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void print_frame(const char *label, const uint8_t frame[SECOC_FRAME_LEN])
{
    printf("%s:", label);
    for (size_t i = 0U; i < SECOC_FRAME_LEN; i++) {
        printf(" %02x", (unsigned int)frame[i]);
    }
    printf("\n");
}

static int check(const char *name, int ok)
{
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
    return ok ? 0 : 1;
}

int main(void)
{
    const uint8_t auth_key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t enc_key[AES128_KEY_SIZE] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };
    const uint32_t can_id = 0x123U;
    const uint8_t payload[SECOC_PAYLOAD_LEN] = { 0x12, 0x34, 0x56, 0x78 };
    const uint8_t canary[SECOC_PAYLOAD_LEN]  = { 0xaa, 0xaa, 0xaa, 0xaa };

    cinnamon_ctx_t tx, rx;
    uint8_t frame_42[SECOC_FRAME_LEN];
    uint8_t frame_43[SECOC_FRAME_LEN];
    uint8_t tampered[SECOC_FRAME_LEN];
    uint8_t frame_256[SECOC_FRAME_LEN];
    uint8_t out[SECOC_PAYLOAD_LEN];
    int failed = 0;

    /* 1. Normal TX/RX (FV 41 -> 42) */
    cinnamon_init(&tx, can_id, auth_key, enc_key, 41ULL);
    cinnamon_init(&rx, can_id, auth_key, enc_key, 41ULL);

    failed += check("protect frame_42",
                    cinnamon_protect(&tx, payload, frame_42) == SECOC_OK);
    print_frame("frame_42", frame_42);

    failed += check("payload encrypted and Trunc_FV=0x2a",
                    (memcmp(frame_42, payload, SECOC_PAYLOAD_LEN) != 0) &&
                    (frame_42[7] == 0x2aU));

    memset(out, 0, sizeof(out));
    failed += check("verify frame_42 recovers payload",
                    (cinnamon_verify(&rx, frame_42, out) == SECOC_OK) &&
                    (rx.secoc.fv == 42ULL) &&
                    (memcmp(out, payload, SECOC_PAYLOAD_LEN) == 0));

    /* 2. Replay attack (re-send frame_42) */
    memcpy(out, canary, SECOC_PAYLOAD_LEN);
    failed += check("replay rejected without changing state",
                    (cinnamon_verify(&rx, frame_42, out) == SECOC_ERR_MAC_FAILED) &&
                    (rx.secoc.fv == 42ULL) &&
                    (memcmp(out, canary, SECOC_PAYLOAD_LEN) == 0));

    /* 3. 1-bit tamper on frame_43, then genuine frame_43 still passes */
    cinnamon_protect(&tx, payload, frame_43);
    memcpy(tampered, frame_43, SECOC_FRAME_LEN);
    tampered[0] = (uint8_t)(tampered[0] ^ 0x01U);

    memcpy(out, canary, SECOC_PAYLOAD_LEN);
    failed += check("tampered frame_43 rejected",
                    (cinnamon_verify(&rx, tampered, out) == SECOC_ERR_MAC_FAILED) &&
                    (rx.secoc.fv == 42ULL) &&
                    (memcmp(out, canary, SECOC_PAYLOAD_LEN) == 0));

    memset(out, 0, sizeof(out));
    failed += check("genuine frame_43 still accepted",
                    (cinnamon_verify(&rx, frame_43, out) == SECOC_OK) &&
                    (rx.secoc.fv == 43ULL) &&
                    (memcmp(out, payload, SECOC_PAYLOAD_LEN) == 0));

    /* 4. 8-bit rollover (FV 255 -> 256, wire byte [7] wraps to 0x00) */
    cinnamon_init(&tx, can_id, auth_key, enc_key, 255ULL);
    cinnamon_init(&rx, can_id, auth_key, enc_key, 255ULL);

    cinnamon_protect(&tx, payload, frame_256);
    print_frame("frame_256", frame_256);

    memset(out, 0, sizeof(out));
    failed += check("rollover 255 -> 256 verifies with Trunc_FV=0x00",
                    (frame_256[7] == 0x00U) &&
                    (cinnamon_verify(&rx, frame_256, out) == SECOC_OK) &&
                    (rx.secoc.fv == 256ULL) &&
                    (memcmp(out, payload, SECOC_PAYLOAD_LEN) == 0));

    cinnamon_clear(&tx);
    cinnamon_clear(&rx);

    printf("\nResult: %s (%d failed)\n", failed == 0 ? "ALL PASSED" : "FAILED", failed);
    return failed == 0 ? 0 : 1;
}
