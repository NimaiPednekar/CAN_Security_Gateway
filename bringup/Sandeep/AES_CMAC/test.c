#include <stdio.h>
#include <stdint.h>
#include "aes_cmac.h"

int main(void)
{
    const uint8_t key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c};

    const uint8_t msg[] = {
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};

    aes_cmac_ctx_t ctx;
    uint8_t expected[16];

    aes_cmac_init(&ctx, key);
    aes_cmac_compute(&ctx, msg, sizeof(msg), expected);

    printf("const uint8_t expected[16] = { ");
    for (int i = 0; i < 16; i++)
    {
        printf("0x%02x%s", expected[i], (i < 15) ? ", " : " ");
    }
    printf("};\n\n");

    if (aes_cmac_verify(&ctx, msg, sizeof(msg), expected, 16))
    {
        printf("Valid tag check:    PASS\n");
    }
    else
    {
        printf("Valid tag check:    FAIL\n");
    }

    expected[0] ^= 0x01;
    for (int i = 0; i < 16; i++)
    {
        printf("0x%02x%s", expected[i], (i < 15) ? ", " : " ");
    }
    printf("};\n\n");

    if (!aes_cmac_verify(&ctx, msg, sizeof(msg), expected, 16))
    {
        printf("Tampered tag check: PASS (rejected)\n");
    }
    else
    {
        printf("Tampered tag check: FAIL\n");
    }

    return 0;
}