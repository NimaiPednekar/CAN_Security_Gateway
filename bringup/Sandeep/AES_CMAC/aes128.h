#ifndef AES128H
#define AES128H

#include <stdint.h>

void aes128_init(uint8_t rk[176], const uint8_t key[16]); // a standard nist key / generated key should be passed to init
void aes128_encrypt(const uint8_t rk[176], const uint8_t in[16], uint8_t out[16]);

#endif
