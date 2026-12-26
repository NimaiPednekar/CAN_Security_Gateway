#ifndef CINNAMON_H
#define CINNAMON_H 

#include <stdint.h>
#include "secoc.h"
#include "aes_ctr.h"

// Bytes [0..6] encrypted: 4B Payload + 3B Trunc_MAC. Byte 7 which is Trunc_FV remains unencrypted.
#define CINNAMON_ENC_LEN    7U
#define CINNAMON_T0_LEN     16U
#define CINNAMON_KEY_LEN    16U

typedef struct{
    secoc_ctx_t secoc;  // K_AUTH, can_id, full fv.
    aes_ctr_ctx_t ctr;  // K_ENC (must be independent of K_AUTH)
}cinnamon_ctx_t; 

// Initializes one CAN message ID context.
secoc_status_t cinnamon_init(cinnamon_ctx_t *ctx,
                             uint32_t can_id,
                             const uint8_t auth_key[CINNAMON_KEY_LEN],
                             const uint8_t enc_key[CINNAMON_KEY_LEN],
                             uint64_t initial_fv);

// TX: Authenticates then encrypts [0..6], leaves [7] as plaintext.
secoc_status_t cinnamon_protect(cinnamon_ctx_t *ctx,
                                const uint8_t payload[SECOC_PAYLOAD_LEN],
                                uint8_t secured_frame[SECOC_FRAME_LEN]);

// RX: Reconstructs FV, decrypts[0..6] to a temp buffer, Verify-Before-Commit.
secoc_status_t cinnamon_verify(cinnamon_ctx_t *ctx,
                               const uint8_t secured_frame[SECOC_FRAME_LEN],
                               uint8_t payload_out[SECOC_PAYLOAD_LEN]);

void cinnamon_clear(cinnamon_ctx_t *ctx);

#endif
