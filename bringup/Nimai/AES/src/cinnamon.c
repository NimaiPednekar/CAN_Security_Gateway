#include "../inc/cinnamon.h"
#include <string.h>

static void secure_zero(void *buf, size_t len){

    volatile uint8_t *p = (volatile uint8_t *)buf;
    while(len-- > 0U){
        *p++ = 0U;
    }
}

static void store_be32(uint8_t out[4], uint32_t val){

    out[0] = (uint8_t)((val >> 24) & 0xFFU);
    out[1] = (uint8_t)((val >> 16) & 0xFFU);
    out[2] = (uint8_t)((val >> 8) & 0xFFU);
    out[3] = (uint8_t)(val & 0xFFU);
}

static void store_be64(uint8_t out[8], uint64_t val){

    out[0] = (uint8_t)((val >> 56) & 0xFFULL);
    out[1] = (uint8_t)((val >> 48) & 0xFFULL);
    out[2] = (uint8_t)((val >> 40) & 0xFFULL);
    out[3] = (uint8_t)((val >> 32) & 0xFFULL);
    out[4] = (uint8_t)((val >> 24) & 0xFFULL);
    out[5] = (uint8_t)((val >> 16) & 0xFFULL);
    out[6] = (uint8_t)((val >> 8) & 0xFFULL);
    out[7] = (uint8_t)(val & 0xFFULL);
}

// 16-byte AES-128-CTR Initial Counter Block (T0):
// [0..3]       CAN_ID          (32-bit BE) - prevents cross-ID keystream reuse
// [4..11]      Full_FV         (64-bit BE) - prevents frame-to-frame reuse 
// [12..15]     Block_index     (32-bit BE, 0) - safe for multi-block CTR if we ever implement on CAN-FD
static void build_t0(uint32_t can_id, uint64_t full_fv, uint8_t t0[CINNAMON_T0_LEN]){
    
    store_be32(&t0[0], can_id);
    store_be64(&t0[4], full_fv);
    store_be32(&t0[12], 0U);
}

secoc_status_t cinnamon_init(cinnamon_ctx_t *ctx,
                             uint32_t can_id,
                             const uint8_t auth_key[CINNAMON_KEY_LEN],
                             const uint8_t enc_key[CINNAMON_KEY_LEN],
                             uint64_t initial_fv){

    if(ctx == NULL || auth_key == NULL || enc_key == NULL){
        return SECOC_ERR_PARAM;
    }

    secoc_status_t st = secoc_init(&ctx->secoc, can_id, auth_key, initial_fv);
    if(st != SECOC_OK){
        return st;
    }

    aes_ctr_init(&ctx->ctr, enc_key);
    return SECOC_OK;
}

secoc_status_t cinnamon_protect(cinnamon_ctx_t *ctx,
                                const uint8_t payload[SECOC_PAYLOAD_LEN],
                                uint8_t secured_frame[SECOC_FRAME_LEN]){

    if(ctx == NULL || payload == NULL || secured_frame == NULL){
        return SECOC_ERR_PARAM;
    }

    uint8_t plain_frame[SECOC_FRAME_LEN];
    uint8_t enc_frame[SECOC_FRAME_LEN];
    uint8_t t0[CINNAMON_T0_LEN];
    uint64_t prev_fv = ctx->secoc.fv;

    // 1. Authenticate and pack [Payload(4B) | Trunc_MAC(3B) | Trunc_FV(1B)]
    secoc_status_t st = secoc_protect(&ctx->secoc, payload, plain_frame);
    if(st != SECOC_OK){
        secure_zero(plain_frame, sizeof(plain_frame));
        return st;
    }

    // 2. Build T0 using the newly committed TX Full_FV
    build_t0(ctx->secoc.can_id, ctx->secoc.fv, t0);

    // 3. Encrypt [0..6] with AES-128-CTR, keep [7] in plaintext.
    if(aes_ctr_encrypt(&ctx->ctr, t0, plain_frame, enc_frame, CINNAMON_ENC_LEN) != 0){
        ctx->secoc.fv = prev_fv; // Roll back so a failed call does not increment fv.
        secure_zero(t0, sizeof(t0));
        secure_zero(plain_frame, sizeof(plain_frame));
        secure_zero(enc_frame, sizeof(enc_frame));
        return SECOC_ERR_PARAM;
    }
    enc_frame[SECOC_FRAME_LEN - 1U] = plain_frame[SECOC_FRAME_LEN - 1U];

    // 4. Copy to output
    memcpy(secured_frame, enc_frame, SECOC_FRAME_LEN);

    secure_zero(t0, sizeof(t0));
    secure_zero(plain_frame, sizeof(plain_frame));
    secure_zero(enc_frame, sizeof(enc_frame));
    return SECOC_OK;
}

secoc_status_t cinnamon_verify(cinnamon_ctx_t *ctx,
                               const uint8_t secured_frame[SECOC_FRAME_LEN],
                               uint8_t payload_out[SECOC_PAYLOAD_LEN]){

    if(ctx == NULL || secured_frame == NULL || payload_out == NULL){
        return SECOC_ERR_PARAM;
    }

    uint64_t candidate_fv = 0U;
    uint8_t t0[CINNAMON_T0_LEN];
    uint8_t dec_frame[SECOC_FRAME_LEN];
    uint8_t rx_trunc_fv = secured_frame[SECOC_FRAME_LEN - 1U];

    // 1. Reconstruct candidate Full_FV from plaintext byte [7] 
    secoc_status_t st = secoc_reconstruct_fv(ctx->secoc.fv, rx_trunc_fv, &candidate_fv);
    if(st != SECOC_OK){
        return st;
    }

    // 2. Build T0 from expected CAN_ID and candidate_fv 
    build_t0(ctx->secoc.can_id, candidate_fv, t0);

    // 3. Decrypt [0..6] into local buffer
    if(aes_ctr_encrypt(&ctx->ctr, t0, secured_frame, dec_frame, CINNAMON_ENC_LEN) != 0){
        secure_zero(t0, sizeof(t0));
        secure_zero(dec_frame, sizeof(dec_frame));
        return SECOC_ERR_PARAM;
    }
    dec_frame[SECOC_FRAME_LEN - 1U] = rx_trunc_fv;
    
    // 4. Verify-Before-Commit: updates fv and payload_out only if valid == 1
    st = secoc_verify(&ctx->secoc, dec_frame, payload_out);

    secure_zero(t0, sizeof(t0));
    secure_zero(dec_frame, sizeof(dec_frame));
    return st;
}

void cinnamon_clear(cinnamon_ctx_t *ctx){

    if(ctx == NULL){
        return;
    }

    secoc_clear(&ctx->secoc);
    secure_zero(&ctx->ctr, sizeof(ctx->ctr));
}
