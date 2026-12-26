#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "inc/aes_ctr.h"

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
    /* NIST SP 800-38A F.5.1 — AES-128-CTR */
    const uint8_t key[AES128_KEY_SIZE] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    const uint8_t iv[AES128_BLOCK_SIZE] = {
        0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
        0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff
    };
    const uint8_t pt[AES128_BLOCK_SIZE] = {
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a
    };
    const uint8_t expected_ct[AES128_BLOCK_SIZE] = {
        0x87, 0x4d, 0x61, 0x91, 0xb6, 0x20, 0xe3, 0x26,
        0x1b, 0xef, 0x68, 0x64, 0x99, 0x0d, 0xb6, 0xce
    };

    aes_ctr_ctx_t ctx;
    uint8_t buf[AES128_BLOCK_SIZE];
    uint8_t dec[AES128_BLOCK_SIZE];

    aes_ctr_init(&ctx, key);

    /* 1. Full 16-byte block encrypt */
    if (aes_ctr_encrypt(&ctx, iv, pt, buf, 16U) != 0 ||
        memcmp(buf, expected_ct, 16U) != 0)
    {
        printf("[FAIL] AES-CTR 16-byte mismatch\n");
        return 1;
    }
    print_hex("AES-CTR 16B CT     : ", buf, 16U);

    /* 2. 7-byte encrypt + decrypt round-trip (CINNAMON encrypted span) */
    memset(buf, 0, sizeof(buf));
    memset(dec, 0, sizeof(dec));
    if (aes_ctr_encrypt(&ctx, iv, pt, buf, 7U) != 0 ||
        memcmp(buf, expected_ct, 7U) != 0 ||
        aes_ctr_encrypt(&ctx, iv, buf, dec, 7U) != 0 ||
        memcmp(dec, pt, 7U) != 0)
    {
        printf("[FAIL] AES-CTR 7-byte round-trip failed\n");
        return 1;
    }
    print_hex("AES-CTR 7B CT      : ", buf, 7U);

    /* 3. Multi-block round-trip (exercises counter increment across 16B boundary) */
    const uint8_t pt_20[20] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
        0x10, 0x11, 0x12, 0x13
    };
    uint8_t ct_20[20];
    uint8_t dec_20[20];
    if (aes_ctr_encrypt(&ctx, iv, pt_20, ct_20, sizeof(pt_20)) != 0 ||
        memcmp(ct_20, pt_20, sizeof(pt_20)) == 0 ||
        aes_ctr_encrypt(&ctx, iv, ct_20, dec_20, sizeof(ct_20)) != 0 ||
        memcmp(dec_20, pt_20, sizeof(pt_20)) != 0)
    {
        printf("[FAIL] AES-CTR 20-byte multi-block round-trip failed\n");
        return 1;
    }

    /* 4. Zero-length guard */
    if (aes_ctr_encrypt(&ctx, iv, NULL, NULL, 0U) != 0)
    {
        printf("[FAIL] AES-CTR len=0 guard failed\n");
        return 1;
    }

    aes_ctr_clear(&ctx);
    printf("[PASS] NIST SP 800-38A AES-128-CTR (16B, 7B round-trip, 20B multi-block, len=0)\n");
    return 0;
}
