#include "../inc/aes128.h"

// S-Box 
static const uint8_t sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Round Constants
static const uint8_t rcon[11] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

// Helper Functions
static void add_round_key(uint8_t state[AES128_BLOCK_SIZE], const uint8_t rk[AES128_BLOCK_SIZE]){
    for(int i = 0; i < AES128_BLOCK_SIZE; i++){
        state[i] ^= rk[i];
    }
}

static void sub_bytes(uint8_t state[AES128_BLOCK_SIZE]){
    for(int i = 0; i < AES128_BLOCK_SIZE; i++){
        state[i] = sbox[state[i]];
    }
}

static uint8_t xtime(uint8_t x){
    // multiplying by 0x02 is same as left shifting by 1
    // then, if msb is 0, done with multiplication
    // if 1, have to reduce with irreducible polynomial = x^8 + x^4 + x^3 + x + 1 = 0x1b
    // Note that the polynomial directly translates to 0x11b, but we use 0x1b as the but mask for overflow reduction.
    return ((x << 1) ^ ((x & 0x80 ? 0x1b : 0x00)));
}

static void shift_rows(uint8_t state[AES128_BLOCK_SIZE]){

    // Structure of state
    // s0 s4 s8  s12
    // s1 s5 s9  s13
    // s2 s6 s10 s14
    // s3 s7 s11 s15

    // Row 0 will remain the same
    
    uint8_t temp;

    // Row 1 - like rotate left by 1
    temp = state[1];
    state[1] = state[5];
    state[5] = state[9];
    state[9] = state[13];
    state[13] = temp;

    // Row 2 - like rotate left by 2
    temp = state[2];
    state[2] = state[10];
    state[10] = temp;
    temp = state[6];
    state[6] = state[14];
    state[14] = temp;

    // Row 3 - like rotate left by 3
    temp = state[15];
    state[15] = state[11];
    state[11] = state[7];
    state[7] = state[3];
    state[3] = temp;
    
}

static void mix_column(uint8_t state[AES128_BLOCK_SIZE]){

    // Computation
    // 02 03 01 01|   |s0 s4 s8  s12
    // 01 02 03 01|   |s1 s5 s9  s13
    // 01 01 02 03| * |s2 s6 s10 s14
    // 03 01 01 02|   |s3 s7 s11 s15

    for(int i = 0; i < 4; i++){
    
        uint8_t j = i*4;

        uint8_t a0 = state[j + 0];
        uint8_t a1 = state[j + 1];
        uint8_t a2 = state[j + 2];
        uint8_t a3 = state[j + 3];
        
        // xtime(a0) = [02].a0,
        // [03].a0 = xtime[a0]^a0
        // below is just the expansion of the above matrix multiplication.
        state[j + 0] = xtime(a0) ^ (xtime(a1) ^ a1) ^ a2 ^ a3;
        state[j + 1] = a0 ^ xtime(a1) ^ (xtime(a2) ^ a2) ^ a3;
        state[j + 2] = a0 ^ a1 ^ xtime(a2) ^ (xtime(a3) ^ a3);
        state[j + 3] = (xtime(a0) ^ a0) ^ a1 ^ a2 ^ xtime(a3);
    }

}

static void secure_zero(void *buf, size_t len){

    volatile uint8_t *p = (volatile uint8_t *)buf;
    while(len-- > 0U){
        *p++ = 0U;
    }
}

void aes128_init(aes128_ctx_t *ctx, const uint8_t key[AES128_KEY_SIZE]){

    if(ctx == NULL || key == NULL){
        return;
    }

    uint8_t *rk = ctx->round_keys;
    uint8_t temp[4];
    uint8_t bytes_generated = AES128_KEY_SIZE;
    uint8_t rcon_id = 1; // Set as 1 as the array is 0 indexed but the calculations use normal indexing.

    // Setting Round Key 0 which is the input key itself - Master Key
    for(int i = 0; i < AES128_KEY_SIZE; i++){
        rk[i] = key[i];
    }

    while(bytes_generated < AES128_ROUND_KEYS_SIZE){

        // Grab the previous 4 bytes.
        for(int i = 0; i < 4; i++){
            temp[i] = rk[bytes_generated - 4 + i];
        }

        // Apply g() at the start of every 16 bytes in the round key array
        if((bytes_generated % AES128_KEY_SIZE) == 0){

            // 1. Rotate Word
            uint8_t last_byte = temp[0];
            temp[0] = temp[1];
            temp[1] = temp[2];
            temp[2] = temp[3];
            temp[3] = last_byte;

            // 2. Substitute Word
            temp[0] = sbox[temp[0]];
            temp[1] = sbox[temp[1]];
            temp[2] = sbox[temp[2]];
            temp[3] = sbox[temp[3]];

            // Round Constant
            temp[0] ^= rcon[rcon_id++];
        }

        for(int i = 0; i < 4; i++){
            rk[bytes_generated + i] = rk[bytes_generated - 16 + i] ^ temp[i];
        }
        
        // A batch of 4 bytes was generated, so increment by 4
        bytes_generated += 4;
    }
}

void aes128_encrypt(const aes128_ctx_t *ctx, const uint8_t in[AES128_BLOCK_SIZE], uint8_t out[AES128_BLOCK_SIZE]){

    if(ctx == NULL || in == NULL || out == NULL){
        return;
    }
    
    const uint8_t *rk = ctx->round_keys;
    uint8_t state[AES128_BLOCK_SIZE];

    for(int i = 0; i < AES128_BLOCK_SIZE; i++){
        state[i] = in[i];
    }

    // Round 0
    add_round_key(state, &rk[0]);

    // 4 layers for every round except the last one
    for(int i = 1; i <= 9; i++){
        sub_bytes(state);
        shift_rows(state);
        mix_column(state);
        add_round_key(state, &rk[i*AES128_BLOCK_SIZE]);
    }
    
    // Last Round, skips mix column
    sub_bytes(state);
    shift_rows(state);
    add_round_key(state, &rk[160]);

    for(int i = 0; i < AES128_BLOCK_SIZE; i++){
        out[i] = state[i];
    }
}

void aes128_clear(aes128_ctx_t *ctx)
{
    if (ctx != NULL)
    {
        secure_zero(ctx, sizeof(*ctx));
    }
}


