#include <stdio.h>
#include "aes128.h"

int main(){

    uint8_t rk[176]; // 10 round keys + 1 initial key
                     // 11 round keys * 16 bytes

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

    return 0;
}
