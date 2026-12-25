#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "inc/aes_ctr.h"
#include "inc/aes_cmac.h"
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

static int test_aes128_and_ctr(void)
{
    /* 1. FIPS 197 Appendix B — AES-128 Block Encrypt */
    const uint8_t key[AES128_KEY_SIZE] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };
    const uint8_t in[AES128_BLOCK_SIZE] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };
    const uint8_t expected_aes_ct[AES128_BLOCK_SIZE] = {
        0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
        0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a
    };

    aes128_ctx_t aes_ctx;
    uint8_t out[AES128_BLOCK_SIZE];

    aes128_init(&aes_ctx, key);
    aes128_encrypt(&aes_ctx, in, out);
    print_hex("AES-128 Ciphertext : ", out, sizeof(out));

    if (memcmp(out, expected_aes_ct, sizeof(expected_aes_ct)) != 0)
    {
        printf("[FAIL] FIPS 197 AES-128 mismatch\n");
        return 1;
    }
    printf("[PASS] FIPS 197 AES-128\n");

    /* 2. NIST SP 800-38A F.5.1 — AES-128-CTR */
    const uint8_t ctr_key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t ctr_iv[AES128_BLOCK_SIZE] = {
        0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
        0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff
    };
    const uint8_t ctr_pt[AES128_BLOCK_SIZE] = {
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a
    };
    const uint8_t expected_ctr_ct[AES128_BLOCK_SIZE] = {
        0x87, 0x4d, 0x61, 0x91, 0xb6, 0x20, 0xe3, 0x26,
        0x1b, 0xef, 0x68, 0x64, 0x99, 0x0d, 0xb6, 0xce
    };

    aes_ctr_ctx_t ctr_ctx;
    uint8_t ctr_buf[AES128_BLOCK_SIZE];
    uint8_t ctr_dec[AES128_BLOCK_SIZE];

    aes_ctr_init(&ctr_ctx, ctr_key);

    /* Full 16-byte encrypt */
    if (aes_ctr_encrypt(&ctr_ctx, ctr_iv, ctr_pt, ctr_buf, 16U) != 0 ||
        memcmp(ctr_buf, expected_ctr_ct, 16U) != 0)
    {
        printf("[FAIL] AES-CTR 16-byte mismatch\n");
        return 1;
    }
    print_hex("AES-CTR 16B CT     : ", ctr_buf, 16U);

    /* 7-byte encrypt + decrypt round-trip */
    memset(ctr_buf, 0, sizeof(ctr_buf));
    memset(ctr_dec, 0, sizeof(ctr_dec));
    if (aes_ctr_encrypt(&ctr_ctx, ctr_iv, ctr_pt, ctr_buf, 7U) != 0 ||
        memcmp(ctr_buf, expected_ctr_ct, 7U) != 0 ||
        aes_ctr_encrypt(&ctr_ctx, ctr_iv, ctr_buf, ctr_dec, 7U) != 0 ||
        memcmp(ctr_dec, ctr_pt, 7U) != 0)
    {
        printf("[FAIL] AES-CTR 7-byte round-trip failed\n");
        return 1;
    }
    print_hex("AES-CTR 7B CT      : ", ctr_buf, 7U);

    /* Zero-length guard */
    if (aes_ctr_encrypt(&ctr_ctx, ctr_iv, NULL, NULL, 0U) != 0)
    {
        printf("[FAIL] AES-CTR len=0 guard failed\n");
        return 1;
    }

    aes128_clear(&aes_ctx);
    aes_ctr_clear(&ctr_ctx);
    printf("[PASS] NIST SP 800-38A AES-128-CTR (16B, 7B round-trip, len=0)\n");
    return 0;
}

static int test_cmac(void)
{
    /* 3. NIST SP 800-38B Appendix D.1 — AES-128-CMAC */
    const uint8_t cmac_key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t cmac_msg[40] = {
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
        0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c,
        0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
        0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11
    };
    const uint8_t expected_mac_0b[AES128_BLOCK_SIZE] = {
        0xbb, 0x1d, 0x69, 0x29, 0xe9, 0x59, 0x37, 0x28,
        0x7f, 0xa3, 0x7d, 0x12, 0x9b, 0x75, 0x67, 0x46
    };
    const uint8_t expected_mac_16b[AES128_BLOCK_SIZE] = {
        0x07, 0x0a, 0x16, 0xb4, 0x6b, 0x4d, 0x41, 0x44,
        0xf7, 0x9b, 0xdd, 0x9d, 0xd0, 0x4a, 0x28, 0x7c
    };
    const uint8_t expected_mac_40b[AES128_BLOCK_SIZE] = {
        0xdf, 0xa6, 0x67, 0x47, 0xde, 0x9a, 0xe6, 0x30,
        0x30, 0xca, 0x32, 0x61, 0x14, 0x97, 0xc8, 0x27
    };

    aes_cmac_ctx_t cmac_ctx;
    uint8_t mac_out[AES128_BLOCK_SIZE];
    aes_cmac_init(&cmac_ctx, cmac_key);

    aes_cmac_compute(&cmac_ctx, NULL, 0U, mac_out);
    if (memcmp(mac_out, expected_mac_0b, 16U) != 0)
    {
        printf("[FAIL] CMAC 0-byte mismatch\n");
        return 1;
    }

    aes_cmac_compute(&cmac_ctx, cmac_msg, 16U, mac_out);
    if (memcmp(mac_out, expected_mac_16b, 16U) != 0)
    {
        printf("[FAIL] CMAC 16-byte mismatch\n");
        return 1;
    }

    aes_cmac_compute(&cmac_ctx, cmac_msg, 40U, mac_out);
    if (memcmp(mac_out, expected_mac_40b, 16U) != 0)
    {
        printf("[FAIL] CMAC 40-byte mismatch\n");
        return 1;
    }

    uint8_t bad_mac[3] = { 0x07, 0x0a, 0x17 };
    if (aes_cmac_verify(&cmac_ctx, cmac_msg, 16U, expected_mac_16b, 3U) != 1 ||
        aes_cmac_verify(&cmac_ctx, cmac_msg, 16U, bad_mac, 3U) != 0)
    {
        printf("[FAIL] CMAC 3-byte verify / tamper check failed\n");
        return 1;
    }

    printf("[PASS] NIST SP 800-38B AES-128-CMAC (0B, 16B, 40B, 3B verify)\n");
    return 0;
}

static int test_secoc(void)
{
    /* 4. AUTOSAR SecOC Profile 1 (24Bit-CMAC-8Bit-FV) */
    const uint8_t auth_key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t payload[SECOC_PAYLOAD_LEN] = { 0x12, 0x34, 0x56, 0x78 };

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

    /* 4a. Normal progression: FV 41 -> 42 */
    if (secoc_protect(&tx, payload, frame_42) != SECOC_OK || tx.fv != 42ULL || frame_42[SECOC_FV_OFFSET] != 42U)
    {
        printf("[FAIL] SecOC normal protect\n");
        return 1;
    }
    print_hex("SecOC Frame FV=42  : ", frame_42, SECOC_FRAME_LEN);

    if (secoc_verify(&rx, frame_42, rx_out) != SECOC_OK || rx.fv != 42ULL || memcmp(rx_out, payload, SECOC_PAYLOAD_LEN) != 0)
    {
        printf("[FAIL] SecOC normal verify\n");
        return 1;
    }

    /* 4b. Dropped-frame recovery: TX jumps 42 -> 50 */
    tx.fv = 49ULL;
    if (secoc_protect(&tx, payload, frame_50) != SECOC_OK || secoc_verify(&rx, frame_50, rx_out) != SECOC_OK || rx.fv != 50ULL)
    {
        printf("[FAIL] SecOC dropped-frame recovery\n");
        return 1;
    }

    /* 4c. Replay attack: frame_42 rejected and rx_out / rx.fv untouched */
    memset(rx_out, 0xAA, sizeof(rx_out));
    if (secoc_verify(&rx, frame_42, rx_out) != SECOC_ERR_MAC_FAILED ||
        rx.fv != 50ULL || rx_out[0] != 0xAAU)
    {
        printf("[FAIL] SecOC replay rejection / verify-before-commit\n");
        return 1;
    }

    /* 4d. 1-bit tamper in payload (0), MAC (4), and Trunc_FV (7) */
    secoc_protect(&tx, payload, frame_51);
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

    /* Valid frame_51 must still succeed after failed tampered frames */
    if (secoc_verify(&rx, frame_51, rx_out) != SECOC_OK || rx.fv != 51ULL)
    {
        printf("[FAIL] SecOC valid frame after tamper rejection\n");
        return 1;
    }

    /* 4e. 8-bit rollover: FV 255 -> 256 (Trunc_FV wraps 0xFF -> 0x00) */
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

    /* 4f. Cross-ID spoofing: valid 0x123 frame verified under 0x124 context */
    secoc_init(&rx_other_id, 0x124U, auth_key, 255ULL);
    if (secoc_verify(&rx_other_id, frame_256, rx_out) != SECOC_ERR_MAC_FAILED ||
        rx_other_id.fv != 255ULL)
    {
        printf("[FAIL] SecOC cross-ID binding\n");
        return 1;
    }

    /* 4g. In-place protect & verify (FV 256 -> 257) */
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

int main(void)
{
    if (test_aes128_and_ctr() != 0)
    {
        return 1;
    }
    if (test_cmac() != 0)
    {
        return 1;
    }
    if (test_secoc() != 0)
    {
        return 1;
    }
    return 0;
}
