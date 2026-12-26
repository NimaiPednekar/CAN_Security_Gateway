#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "inc/aes_cmac.h"

int main(void)
{
    /* NIST SP 800-38B Appendix D.1 — AES-128-CMAC */
    const uint8_t key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t msg[40] = {
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a,
        0xae, 0x2d, 0x8a, 0x57, 0x1e, 0x03, 0xac, 0x9c,
        0x9e, 0xb7, 0x6f, 0xac, 0x45, 0xaf, 0x8e, 0x51,
        0x30, 0xc8, 0x1c, 0x46, 0xa3, 0x5c, 0xe4, 0x11
    };
    const uint8_t expected_0b[AES128_BLOCK_SIZE] = {
        0xbb, 0x1d, 0x69, 0x29, 0xe9, 0x59, 0x37, 0x28,
        0x7f, 0xa3, 0x7d, 0x12, 0x9b, 0x75, 0x67, 0x46
    };
    const uint8_t expected_16b[AES128_BLOCK_SIZE] = {
        0x07, 0x0a, 0x16, 0xb4, 0x6b, 0x4d, 0x41, 0x44,
        0xf7, 0x9b, 0xdd, 0x9d, 0xd0, 0x4a, 0x28, 0x7c
    };
    const uint8_t expected_40b[AES128_BLOCK_SIZE] = {
        0xdf, 0xa6, 0x67, 0x47, 0xde, 0x9a, 0xe6, 0x30,
        0x30, 0xca, 0x32, 0x61, 0x14, 0x97, 0xc8, 0x27
    };

    aes_cmac_ctx_t ctx;
    uint8_t mac_out[AES128_BLOCK_SIZE];
    aes_cmac_init(&ctx, key);

    /* 1. Empty message (0B, uses K2 + 0x80 padding) */
    aes_cmac_compute(&ctx, NULL, 0U, mac_out);
    if (memcmp(mac_out, expected_0b, 16U) != 0)
    {
        printf("[FAIL] CMAC 0-byte mismatch\n");
        return 1;
    }

    /* 2. Exact single block (16B, uses K1, SecOC hot path) */
    aes_cmac_compute(&ctx, msg, 16U, mac_out);
    if (memcmp(mac_out, expected_16b, 16U) != 0)
    {
        printf("[FAIL] CMAC 16-byte mismatch\n");
        return 1;
    }

    /* 3. Multi-block partial tail (40B, chaining + K2) */
    aes_cmac_compute(&ctx, msg, 40U, mac_out);
    if (memcmp(mac_out, expected_40b, 16U) != 0)
    {
        printf("[FAIL] CMAC 40-byte mismatch\n");
        return 1;
    }

    /* 4. Truncated 3-byte constant-time verify & tamper rejection */
    const uint8_t bad_mac[3] = { 0x07, 0x0a, 0x17 };
    if (aes_cmac_verify(&ctx, msg, 16U, expected_16b, 3U) != 1 ||
        aes_cmac_verify(&ctx, msg, 16U, bad_mac, 3U) != 0)
    {
        printf("[FAIL] CMAC 3-byte verify / tamper check failed\n");
        return 1;
    }

    printf("[PASS] NIST SP 800-38B AES-128-CMAC (0B, 16B, 40B, 3B verify)\n");
    return 0;
}
