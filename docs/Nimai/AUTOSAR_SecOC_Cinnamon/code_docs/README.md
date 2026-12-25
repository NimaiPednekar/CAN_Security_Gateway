# SecOC Flow

## File Structure and Dependencies

- `src/aes128.c` / `inc/aes128.h`: Standalone FIPS 197 AES-128 block cipher (`aes128_ctx_t`).

- `src/aes_ctr.c` / `inc/aes_ctr.h`: Standalone NIST SP 800-38A AES-128-CTR module (used by CINNAMON).

- `src/aes_cmac.c` / `inc/aes_cmac.h`: Standalone NIST SP 800-38B AES-128-CMAC module (`aes_cmac_ctx_t`).

- `src/secoc.c` / `inc/secoc.h`: Plain AUTOSAR SecOC framing, freshness reconstruction and Verify-Before-Commit logic (depends only on `aes128` and `aes_cmac`).

- `tests/test_aes128.c`, `tests/test_aes_ctr.c`, `tests/test_aes_cmac.c`, `tests/test_secoc.c`: Standalone host test programs—each file has its own `main()` so modules can be compiled and verified independently.

## Frame and Internal Buffer Layout 


| Buffer | Location | Bytes | Field | Exact Encoding |
| --- | --- | --- | --- | --- |
| `secured_frame[8]` | Transmitted on CAN bus | `[0..3]` | Authentic Payload | 4 bytes (plaintext) |
| `secured_frame[8]` | Transmitted on CAN bus | `[4..6]` | `Trunc_MAC` | First 24 MSBs of AES-128-CMAC (`full_mac[0..2]`) |
| `secured_frame[8]` | Transmitted on CAN bus | `[7]` | `Trunc_FV` | Lowest 8 bits of `Full_FV` (`next_fv & 0xFFULL`) |
| `auth_data[16]` | Local stack only (`build_auth_data()`) | `[0..3]` | `can_id` (`DataID`) | 32-bit Big-Endian (`store_be32()`) |
| `auth_data[16]` | Local stack only (`build_auth_data()`) | `[4..7]` | Authentic Payload | 4 bytes, raw copy (`memcpy()`) |
| `auth_data[16]` | Local stack only (`build_auth_data()`) | `[8..15]` | `full_fv` | 64-bit Big-Endian (`store_be64()`) |

- **Why 16 bytes:** 4 + 4 + 8 = 16 bytes fills one complete AES-128 block, so **aes_cmac_compute()** XORs directly with subkey **K1** and executes a single **aes128_encrypt()** call per frame with no padding.

- **Why explicit Big-Endian:** Using **store_be32()** and **store_be64()** ensures Little-Endian targets (STM32F407) build identical **auth_data** bytes. **auth_data** is never sent over the bus.

## API and Status Codes (`secoc.h`)

### Context Struct (`secoc_ctx_t`):

- `cmac` (`aes_cmac_ctx_t`): Expanded `K_AUTH` round keys (176 bytes) plus CMAC subkeys `K1` and `K2`.

- `can_id` (`uint32_t`): Raw 11-bit or 29-bit CAN identifier (no IDE/RTR flag bits).

- `fv` (`uint64_t`): Last transmitted freshness value on TX, or last verified freshness value on RX.

### Public Functions: 

- `secoc_init(ctx, can_id, auth_key, initial_fv)`: Initializes one context for a single CAN message ID; pass 0 on fresh boot so the first transmitted frame uses FV = 1.

- `secoc_protect(ctx, payload, secured_frame)`: Sender-side framing; safe for in-place use (payload ==> secured_frame).

- `secoc_verify(ctx, secured_frame, payload_out)`: Receiver-side verification using Verify-Before-Commit; safe for in-place use (secured_frame ==> payload_out).

- `secoc_clear(ctx)`: Zeroes key material, can_id, and fv in ctx using secure_zero().

### Return Codes (`secoc_status_t`):

| Enum Name | Value | Meaning |
| --- | --- | --- |
| SECOC_OK | 0 | Setup complete (`init`), frame built (`protect`), or frame verified and committed (`verify`) |
| SECOC_ERR_PARAM | -1 | A required pointer argument was `NULL` |
| SECOC_ERR_MAC_FAILED | -2 | Tag check failed (tamper, replay, duplicate, wrong CAN ID, or out-of-window drop) |
| SECOC_ERR_FV_OVERFLOW | -3 | 64-bit `fv` reached its maximum allowed value; wraparound refused |

## Execution Flows

### Setup 

![Diagram](images/secoc_init.png)

### Sender (TX)

![Diagram](images/secoc_protect.png)

### Receiver (RX)

![Diagram](images/secoc_verify.png)

### Interactive SecOC Pipeline Animation

> **[Launch Interactive SecOC Simulator](https://nimaipednekar.github.io/CAN_Security_Gateway/Nimai/AUTOSAR_SecOC_Cinnamon/code_docs/secoc_simulator.html)**
>
> Opens the full interactive simulator in your browser 
>
> *Offline copy:* Download and open `secoc_simulator.html` (in this folder) in any browser.
