#include "../inc/secoc.h"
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

static void build_auth_data(uint32_t can_id,
                            const uint8_t payload[SECOC_PAYLOAD_LEN],
                            uint64_t full_fv,
                            uint8_t out[SECOC_AUTH_DATA_LEN]){

    store_be32(&out[0], can_id);
    memcpy(&out[4], payload, SECOC_PAYLOAD_LEN);
    store_be64(&out[8], full_fv);
}

secoc_status_t secoc_reconstruct_fv(uint64_t stored_fv, uint8_t rx_trunc_fv, uint64_t *candidate_fv_out){

    if(candidate_fv_out == NULL){
        return SECOC_ERR_PARAM;
    }

    uint64_t upper = stored_fv & ~0xFFULL;
    uint8_t stored_trunc = (uint8_t)(stored_fv & 0xFFULL);

    if(rx_trunc_fv <= stored_trunc){
        if(upper > (UINT64_MAX - 0x100ULL)){
            return 0;
        }
        upper += 0x100ULL;
    }

    *candidate_fv_out = upper | (uint64_t)rx_trunc_fv;
    return SECOC_OK;
}

secoc_status_t secoc_init(secoc_ctx_t *ctx,
                          uint32_t can_id,
                          const uint8_t auth_key[AES128_KEY_SIZE],
                          uint64_t initial_fv){

    if(ctx == NULL || auth_key == NULL){
        return SECOC_ERR_PARAM;
    }

    aes_cmac_init(&ctx->cmac, auth_key);
    ctx->can_id = can_id;
    ctx->fv = initial_fv;

    return SECOC_OK;
}

secoc_status_t secoc_protect(secoc_ctx_t *ctx,
                             const uint8_t payload[SECOC_PAYLOAD_LEN],
                             uint8_t secured_frame[SECOC_FRAME_LEN]){

    if(ctx == NULL || payload == NULL || secured_frame == NULL){
        return SECOC_ERR_PARAM;
    }

    if(ctx->fv == UINT64_MAX){
        return SECOC_ERR_FV_OVERFLOW;
    }

    uint64_t next_fv = ctx->fv + 1ULL;
    uint8_t auth_data[SECOC_AUTH_DATA_LEN];
    uint8_t full_mac[AES128_BLOCK_SIZE];

    build_auth_data(ctx->can_id, payload, next_fv, auth_data);
    aes_cmac_compute(&ctx->cmac, auth_data, SECOC_AUTH_DATA_LEN, full_mac);

    memmove(&secured_frame[0], payload, SECOC_PAYLOAD_LEN);
    memcpy(&secured_frame[SECOC_MAC_OFFSET], full_mac, SECOC_TRUNC_MAC_LEN);
    secured_frame[SECOC_FV_OFFSET] = (uint8_t)(next_fv & 0xFFULL);

    ctx->fv = next_fv;

    secure_zero(auth_data, sizeof(auth_data));
    secure_zero(full_mac, sizeof(full_mac));

    return SECOC_OK;
}

secoc_status_t secoc_verify(secoc_ctx_t *ctx,
                            const uint8_t secured_frame[SECOC_FRAME_LEN],
                            uint8_t payload_out[SECOC_PAYLOAD_LEN]){

    if(ctx == NULL || secured_frame == NULL || payload_out == NULL){
        return SECOC_ERR_PARAM;
    }

    uint8_t rx_trunc_fv = secured_frame[SECOC_FV_OFFSET];
    uint64_t candidate_fv = 0ULL;

    if(secoc_reconstruct_fv(ctx->fv, rx_trunc_fv, &candidate_fv) != SECOC_OK){
        return SECOC_ERR_FV_OVERFLOW;
    }

    uint8_t auth_data[SECOC_AUTH_DATA_LEN];
    build_auth_data(ctx->can_id, &secured_frame[0], candidate_fv, auth_data);

    int valid = aes_cmac_verify(&ctx->cmac,
                                auth_data,
                                SECOC_AUTH_DATA_LEN,
                                &secured_frame[SECOC_MAC_OFFSET],
                                SECOC_TRUNC_MAC_LEN);

    secure_zero(auth_data, sizeof(auth_data));

    if(valid != 1){
        return SECOC_ERR_MAC_FAILED;
    }

    ctx->fv = candidate_fv;
    memmove(payload_out, &secured_frame[0], SECOC_PAYLOAD_LEN);

    return SECOC_OK;
}

void secoc_clear(secoc_ctx_t *ctx){

    if(ctx != NULL){
        secure_zero(ctx, sizeof(*ctx));
    }
}
