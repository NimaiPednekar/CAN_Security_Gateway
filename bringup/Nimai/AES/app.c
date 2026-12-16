#include <stdio.h>
#include <string.h>
#include "aes_ctr.h"

int main(){

    uint8_t rk[176]; // 10 round keys + 1 initial key
                     // 11 round keys * 16 bytes

    // AES Test
    const uint8_t key[16] = {
        0x00, 0x01, 0x02, 0x03 ,0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f    
    };

    const uint8_t in[16] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };

    uint8_t out[16];
    
    aes128_init(rk, key);
    aes128_encrypt(rk, in, out);

    printf("Ciphertext: ");
    for(int i = 0; i < 16; i++){
        printf("%02x ", out[i]);
    }
    printf("\n");

    // AES-CTR Test 
    const uint8_t ctr_key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };

    const uint8_t ctr_iv[16] = {
        0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7,
        0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff
    };

    const uint8_t ctr_pt[16] = {
        0x6b, 0xc1, 0xbe, 0xe2, 0x2e, 0x40, 0x9f, 0x96,
        0xe9, 0x3d, 0x7e, 0x11, 0x73, 0x93, 0x17, 0x2a
    };

    uint8_t ctr_buf[16];

    aes128_init(rk, ctr_key);
    
    // Full 16-byte encrypt
    if(aes_ctr_encrypt(rk, ctr_iv, ctr_pt, ctr_buf, 16)){
        printf("AES-CTR Failed\n");
        return -1;
    }
    
    printf("AES-CTR Ciphertext : ");
    for(int i = 0; i < 16; i++){
        printf("%02x ", ctr_buf[i]);
    }

    printf("\n");

    // 7-byte encrypt
    memset(ctr_buf, 0, 16);
    if(aes_ctr_encrypt(rk, ctr_iv, ctr_pt, ctr_buf, 7)){
        printf("AES-CTR Failed\n");
        return -1;
    }
    
    printf("AES-CTR Ciphertext : ");
    for(int i = 0; i < 7; i++){
        printf("%02x ", ctr_buf[i]);
    }

    printf("\n");


    return 0;
}
