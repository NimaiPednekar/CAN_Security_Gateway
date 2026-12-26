#ifndef SECOC_H
#define SECOC_H

#include <stddef.h>
#include <stdint.h>
#include "aes_cmac.h"

#define SECOC_PAYLOAD_LEN       4U
#define SECOC_TRUNC_MAC_LEN     3U
#define SECOC_TRUNC_FV_LEN      1U
#define SECOC_FRAME_LEN         8U

#define SECOC_MAC_OFFSET        SECOC_PAYLOAD_LEN
#define SECOC_FV_OFFSET         (SECOC_PAYLOAD_LEN + SECOC_TRUNC_MAC_LEN)
#define SECOC_AUTH_DATA_LEN     16U // 4B CAN_ID + 4B Payload + 8B Full_FV
                                    
typedef enum {
    SECOC_OK                = 0,
    SECOC_ERR_PARAM         = -1,
    SECOC_ERR_MAC_FAILED    = -2,
    SECOC_ERR_FV_OVERFLOW   = -3
} secoc_status_t;

typedef struct {
    aes_cmac_ctx_t cmac;    // Precomputed K_AUTH + K1, K2
    uint32_t can_id;        // Raw CAN ID, no IDE/RTR flag bits
    uint32_t fv;            // Last sent (TX)/ verified (RX) full freshness value.
}secoc_ctx_t;

// Initializes a SecOC context for a single CAN message ID.
secoc_status_t secoc_init(secoc_ctx_t *ctx,
                          uint32_t can_id,
                          const uint8_t auth_key[AES128_KEY_SIZE],
                          uint64_t initial_fv);

// Protects a 4-byte payload into an 8-byte SecOC Profile 1 CAN frame:
// [Payload (4B) || Trunc_MAC (3B) || Trunc_FV (1B)]
secoc_status_t secoc_protect(secoc_ctx_t *ctx,
                             const uint8_t payload[SECOC_PAYLOAD_LEN],
                             uint8_t secured_frame[SECOC_FRAME_LEN]);

// Verifies an 8-byte SecOC Profile 1 CAN frame using Verify-Before-Commit.
// Reconstructs candidate_fv, checks the 24-bit CMAC and updates ctx->fv / writes payload_out 
// only if authentication passes.
secoc_status_t secoc_verify(secoc_ctx_t *ctx,
                            const uint8_t secured_frame[SECOC_FRAME_LEN],
                            uint8_t payload_out[SECOC_PAYLOAD_LEN]);

// Reconstructs candidate 64-bit Full_FV from stored_fv and Trunc_FV byte.
secoc_status_t secoc_reconstruct_fv(uint64_t stored_fv,
                                    uint8_t rx_trunc_fv,
                                    uint64_t *candidate_fv_out);

void secoc_clear(secoc_ctx_t *ctx);

#endif
