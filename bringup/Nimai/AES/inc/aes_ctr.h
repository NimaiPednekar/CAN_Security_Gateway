#ifndef AES_CTR
#define AES_CTR

#include <stdint.h>
#include <stddef.h>
#include "aes128.h"

typedef struct {
    aes128_ctx_t aes;
} aes_ctr_ctx_t;

void aes_ctr_init(aes_ctr_ctx_t *ctx, const uint8_t key[AES128_KEY_SIZE]);
int aes_ctr_encrypt(const aes_ctr_ctx_t *ctx, const uint8_t iv[AES128_BLOCK_SIZE], const uint8_t *in, uint8_t *out, size_t len);
void aes_ctr_clear(aes_ctr_ctx_t *ctx);

#endif
