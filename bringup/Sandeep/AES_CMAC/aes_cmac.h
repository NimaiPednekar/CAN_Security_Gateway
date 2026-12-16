#ifndef AES_CMAC_H
#define AES_CMAC_H

#include "aes128.h"
#include <stddef.h>
#include <stdint.h>

#define AES128_ROUND_KEYS_SIZE 176U // 11 round keys * 16 bytes//
#define AES128_BLOCK_SIZE 16U
#define AES128_KEY_SIZE 16U

typedef struct
{
    uint8_t round_keys[AES128_ROUND_KEYS_SIZE];
    uint8_t k1[AES128_BLOCK_SIZE];
    uint8_t k2[AES128_BLOCK_SIZE];
} aes_cmac_ctx_t;

void aes_cmac_init(aes_cmac_ctx_t *ctx, const uint8_t key[AES128_KEY_SIZE]);

void aes_cmac_compute(const aes_cmac_ctx_t *ctx,
                      const uint8_t *msg,
                      size_t msg_len,
                      uint8_t tag[AES128_BLOCK_SIZE]);

/* Returns 1 if the first tag_len MSBs match in constant time, 0 otherwise */
int aes_cmac_verify(const aes_cmac_ctx_t *ctx,
                    const uint8_t *msg,
                    size_t msg_len,
                    const uint8_t *rx_tag,
                    size_t tag_len);

#endif