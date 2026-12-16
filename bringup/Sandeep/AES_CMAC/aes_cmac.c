#include "aes_cmac.h"
#include <string.h>

#define CMAC_RB 0x87U

static void xor_block(const uint8_t a[AES128_BLOCK_SIZE], const uint8_t b[AES128_BLOCK_SIZE], uint8_t out[AES128_BLOCK_SIZE])
{
    for (size_t i = 0U; i < AES128_BLOCK_SIZE; i++)
    {
        out[i] = (uint8_t)(a[i] ^ b[i]);
    }
}

static void secure_zero(void *buf, size_t len)
{
    volatile uint8_t *p = (volatile uint8_t *)buf;
    while (len-- > 0U)
    {
        *p++ = 0U;
    }
}

static void gf128_double(uint8_t out[AES128_BLOCK_SIZE], const uint8_t in[AES128_BLOCK_SIZE])
{
    uint8_t carry = 0U;

    for (int i = AES128_BLOCK_SIZE - 1; i >= 0; i--)
    {
        uint8_t next_carry = (in[i] & 0x80U) ? 1U : 0U;
        out[i] = (uint8_t)((in[i] << 1) | carry);
        carry = next_carry;
    }

    if (carry == 1U)
    {
        out[AES128_BLOCK_SIZE - 1U] ^= CMAC_RB;
    }
}

void aes_cmac_init(aes_cmac_ctx_t *ctx, const uint8_t key[AES128_KEY_SIZE])
{
    if (ctx == NULL || key == NULL)
    {
        return;
    }

    uint8_t zero[AES128_BLOCK_SIZE] = {0};
    uint8_t L[AES128_BLOCK_SIZE];

    aes128_init(ctx->round_keys, key);
    aes128_encrypt(ctx->round_keys, zero, L);

    gf128_double(ctx->k1, L);
    gf128_double(ctx->k2, ctx->k1);

    secure_zero(L, sizeof(L));
}

void aes_cmac_compute(const aes_cmac_ctx_t *ctx, const uint8_t *msg, size_t msg_len, uint8_t tag[AES128_BLOCK_SIZE])
{
    if (ctx == NULL || tag == NULL || (msg == NULL && msg_len > 0U))
    {
        return;
    }

    size_t n;
    int is_complete;

    if (msg_len == 0U)
    {
        n = 1U;
        is_complete = 0;
    }
    else
    {
        n = (msg_len + (AES128_BLOCK_SIZE - 1U)) / AES128_BLOCK_SIZE;
        is_complete = ((msg_len % AES128_BLOCK_SIZE) == 0U) ? 1 : 0;
    }

    uint8_t x[AES128_BLOCK_SIZE] = {0};
    uint8_t y[AES128_BLOCK_SIZE];
    uint8_t m_last[AES128_BLOCK_SIZE];

    for (size_t i = 0U; i < (n - 1U); i++)
    {
        xor_block(x, msg + (i * AES128_BLOCK_SIZE), y);
        aes128_encrypt(ctx->round_keys, y, x);
    }

    size_t offset = (n - 1U) * AES128_BLOCK_SIZE;
    size_t last_len = msg_len - offset;

    if (is_complete)
    {
        xor_block(msg + offset, ctx->k1, m_last);
    }
    else
    {
        uint8_t padded[AES128_BLOCK_SIZE] = {0};
        if (last_len > 0U)
        {
            memcpy(padded, msg + offset, last_len);
        }
        padded[last_len] = 0x80U;
        xor_block(padded, ctx->k2, m_last);
        secure_zero(padded, sizeof(padded));
    }

    xor_block(x, m_last, y);
    aes128_encrypt(ctx->round_keys, y, tag);

    secure_zero(x, sizeof(x));
    secure_zero(y, sizeof(y));
    secure_zero(m_last, sizeof(m_last));
}

int aes_cmac_verify(const aes_cmac_ctx_t *ctx, const uint8_t *msg, size_t msg_len, const uint8_t *rx_tag, size_t tag_len)
{
    if (ctx == NULL || rx_tag == NULL || tag_len == 0U || tag_len > AES128_BLOCK_SIZE)
    {
        return 0;
    }
    if (msg == NULL && msg_len > 0U)
    {
        return 0;
    }

    uint8_t expected[AES128_BLOCK_SIZE];
    aes_cmac_compute(ctx, msg, msg_len, expected);

    uint8_t diff = 0U;
    for (size_t i = 0U; i < tag_len; i++)
    {
        diff |= (uint8_t)(expected[i] ^ rx_tag[i]);
    }

    secure_zero(expected, sizeof(expected));
    return (diff == 0U) ? 1 : 0;
}