#include "aes_ctr.h"
#include <string.h>

static void inc_counter_be(uint8_t ctr[16]){

    for(int i = 15; i >= 0; i--){
        if(++ctr[i] != 0){
            break;
        }
    }
}

int aes_ctr_encrypt(const uint8_t round_keys[176], const uint8_t iv[16], const uint8_t *in, uint8_t *out, size_t len){

    if(round_keys == NULL || iv == NULL)
        return -1;

    if((len > 0 && in == NULL) || out == NULL)
        return -1;

    uint8_t counter[16]; // Stores initialization vector value
    uint8_t keystream[16]; // Stores generated keystream after encrypting the counter value 
    size_t offset = 0; // Tracks how many bytes have been encrypted

    memcpy(counter, iv, 16); // Copy initialization vector value into counter[]

    while(offset < len){ // Process the input in chunks of upto 16bytes up till len 
        size_t remaining = len - offset; // Number of bytes left to be encryted
        size_t chunk = (remaining < 16) ? remaining : 16; // chunk can be any arbitrary number of bytes (max 16 bytes) 

        aes128_encrypt(round_keys, counter, keystream); // Encrypt the counter, not the plaintext

        for(int i = 0; i < chunk; i++){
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
