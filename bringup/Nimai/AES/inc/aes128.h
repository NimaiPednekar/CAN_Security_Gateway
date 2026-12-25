#ifndef AES128H
#define AES128H

#include <stdint.h>
#include <stddef.h>

#define AES128_KEY_SIZE             16U 
#define AES128_BLOCK_SIZE           16U 
#define AES128_ROUND_KEYS_SIZE      176U // 11 round keys each being 16 bytes

typedef struct {
    uint8_t round_keys[AES128_ROUND_KEYS_SIZE];
}aes128_ctx_t;

void aes128_init(aes128_ctx_t *ctx, const uint8_t key[AES128_KEY_SIZE]); // a standard nist key / generated key should be passed to init
void aes128_encrypt(const aes128_ctx_t *ctx, const uint8_t in[AES128_BLOCK_SIZE], uint8_t out[AES128_BLOCK_SIZE]);
void aes128_clear(aes128_ctx_t *ctx);

#endif
