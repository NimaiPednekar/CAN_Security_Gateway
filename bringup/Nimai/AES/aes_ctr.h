#ifndef AES_CTR
#define AES_CTR

#include <stdint.h>
#include <stddef.h>
#include "aes128.h"

int aes_ctr_encrypt(const uint8_t round_keys[176], const uint8_t iv[16], const uint8_t *in, uint8_t *out, size_t len);

#endif
