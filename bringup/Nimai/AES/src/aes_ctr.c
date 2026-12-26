#include "../inc/aes_ctr.h"
#include <string.h>

static void inc_counter_be(uint8_t ctr[AES128_BLOCK_SIZE]){

    for(int i = 15; i >= 0; i--){
        if(++ctr[i] != 0){
            break;
        }
    }
}

void aes_ctr_init(aes_ctr_ctx_t *ctx, const uint8_t key[AES128_KEY_SIZE]){
    if (ctx == NULL || key == NULL)
    {
        return;
    }

    aes128_init(&ctx->aes, key);
}

int aes_ctr_encrypt(const aes_ctr_ctx_t *ctx, const uint8_t iv[AES128_BLOCK_SIZE], const uint8_t *in, uint8_t *out, size_t len){
    
    if(ctx == NULL || iv == NULL){
        return -1;
    }
    
    if((len > 0U) && ((in == NULL) || (out == NULL))){
        return -1;
    }

    if(len == 0){
        return 0;
    }

    uint8_t counter[AES128_BLOCK_SIZE]; // Stores initialization vector value
    uint8_t keystream[AES128_BLOCK_SIZE]; // Stores generated keystream after encrypting the counter value 
    size_t offset = 0; // Tracks how many bytes have been encrypted

    memcpy(counter, iv, AES128_BLOCK_SIZE); // Copy initialization vector value into counter[]

    while(offset < len){ // Process the input in chunks of upto 16bytes up till len 
        size_t remaining = len - offset; // Number of bytes left to be encryted
        size_t chunk = (remaining < AES128_BLOCK_SIZE) ? remaining : AES128_BLOCK_SIZE; // chunk can be any arbitrary number of bytes (max 16 bytes) 

        aes128_encrypt(&ctx->aes, counter, keystream); // Encrypt the counter, not the plaintext

        for(int i = 0U; i < chunk; i++){
            out[offset + i] = in[offset + i] ^ keystream[i]; // XOR's the generated keydtream with the input 
                                                             // chunk bytes of input starting at offset with first 
                                                             // chunk bytes of keystream
        }

        offset += chunk;

        if(offset < len){ // If another block needs to be processed, increase counter value.
            inc_counter_be(counter);
        }
    }

    return 0;
}

void aes_ctr_clear(aes_ctr_ctx_t *ctx)
{
    if (ctx != NULL)
    {
        aes128_clear(&ctx->aes);
    }
}
