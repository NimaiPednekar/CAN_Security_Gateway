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
> *Offline copy:* Download and open `secoc_simulator.html` (in this folder) in any browser.

---

# CINNAMON Flow

- Layers **AES-128-CTR** confidentiality outside plain SecOC using **Authenticate-then-Encrypt (`AtE`)**. Classic CAN remains at **8 bytes** (`DLC = 8`) with **no padding**, while reusing `secoc.c` and `secoc_reconstruct_fv()` directly.

- In CTR mode, `aes128_encrypt()` runs on the 16-byte counter block `T0` using `K_ENC` to produce a 16-byte keystream block `S0`. Bytes `[0..6]` (`Payload || Trunc_MAC`) are XORed with `S0[0..6]` inside `aes_ctr_encrypt()`. `S0[7..15]` are discarded. Because CTR encryption and decryption are the same XOR operation, both TX and RX call `aes_ctr_encrypt()`.

## Frame and Counter Block (`T0`) Layout

| Buffer | Location | Bytes | Field | Exact Encoding |
| --- | --- | --- | --- | --- |
| `secured_frame[8]` | Transmitted on CAN bus | `[0..3]` | Encrypted Payload | `plain_frame[0..3] ^ S0[0..3]` |
| `secured_frame[8]` | Transmitted on CAN bus | `[4..6]` | Encrypted `Trunc_MAC` | `plain_frame[4..6] ^ S0[4..6]` |
| `secured_frame[8]` | Transmitted on CAN bus | `[7]` | `Trunc_FV` | Plaintext (`next_fv & 0xFFULL`); bypasses CTR |
| `T0[16]` | Local stack only (`build_t0()`) | `[0..3]` | `can_id` | 32-bit Big-Endian (`store_be32()`) |
| `T0[16]` | Local stack only (`build_t0()`) | `[4..11]` | `full_fv` | 64-bit Big-Endian (`store_be64()`) |
| `T0[16]` | Local stack only (`build_t0()`) | `[12..15]` | `Block_Index` | `0x00000000` (32-bit Big-Endian, `store_be32()`) |

- **Why byte `[7]` (`Trunc_FV`) stays plaintext:** The receiver needs `Trunc_FV` first to reconstruct `candidate_fv` and build `T0` before decrypting `[0..6]`. Encrypting `[7]` with `T0` would create a circular dependency.
- **Why `Trunc_MAC` `[4..6]` is encrypted too:** Encrypting all 7 bytes `[0..6]` hides tag structure from passive observers at no extra AES cost, because all 7 bytes fit inside the single keystream block `S0`.
- **Why `T0` binds `can_id`, `full_fv`, and trailing zeroes:**
  - `can_id` prevents keystream reuse across different CAN IDs sharing `K_ENC` at the same `FV`.
  - 64-bit `full_fv` prevents keystream reuse across consecutive frames and avoids repeating every 256 frames (unlike 1-byte `Trunc_FV`).
  - Trailing `0x00000000` at `[12..15]` matches big-endian `inc_counter_be()` in `src/aes_ctr.c`, keeping multi-block extensions (such as 64-byte CAN FD) from colliding with `full_fv + 1`.
  - `T0` is not secret and is not sent on the bus; both nodes rebuild it locally.

## Design & Security Notes

- **Authenticate-then-Encrypt (`AtE`) safety:** AES-CTR uses no padding. On RX, `cinnamon_verify()` decrypts into a local buffer (`dec_frame[8]`), verifies via `secoc_verify()`, scrubs `t0` and `dec_frame` with `secure_zero()` regardless of outcome, and returns the single `SECOC_ERR_MAC_FAILED` error code for tamper, replay, duplicate, wrong CAN ID, or out-of-window drops.
- **Key separation:** Use independent 16-byte keys for `K_AUTH` (CMAC) and `K_ENC` (CTR) rather than sharing one key across both modes.
- **Reboot hazard:** If a sender resets `fv` to `0` on reboot under the same `K_ENC`, it reuses the same `T0` sequence (two-time pad exposure, leaking `P1 ^ P2` even if the receiver drops the frames).
- **Cost on STM32F407:** Adds one AES-128 block operation per frame (`2` total: `1` CMAC + `1` CTR) and one `aes_ctr_ctx_t` (~176 bytes of expanded round keys) per context.
- **Plain vs. CINNAMON wire mismatch:** Frames produced by `secoc_protect()` fail `cinnamon_verify()` and vice versa (`SECOC_ERR_MAC_FAILED`).

## API (`cinnamon.h`)

### Context Struct (`cinnamon_ctx_t`)

- `secoc` (`secoc_ctx_t`): Expanded `K_AUTH` CMAC schedule, `can_id`, and monotonic `fv`.
- `ctr` (`aes_ctr_ctx_t`): Expanded `K_ENC` round keys (176 bytes; independent of `K_AUTH`).

### Public Functions

- `cinnamon_init(ctx, can_id, auth_key, enc_key, initial_fv)`: Initializes both `secoc_ctx_t` and `aes_ctr_ctx_t` for a single CAN message ID using distinct 16-byte `auth_key` and `enc_key`.
- `cinnamon_protect(ctx, payload, secured_frame)`: Calls `secoc_protect()` into a local buffer, builds `T0` from the updated `ctx->secoc.fv`, encrypts bytes `[0..6]` via `aes_ctr_encrypt()`, copies byte `[7]`, and scrubs local buffers. Rolls back `ctx->secoc.fv` if `aes_ctr_encrypt()` fails.
- `cinnamon_verify(ctx, secured_frame, payload_out)`: Calls `secoc_reconstruct_fv()` on plaintext byte `[7]`, builds `T0` from `candidate_fv`, decrypts `[0..6]` into local `dec_frame[8]`, validates via `secoc_verify()` (Verify-Before-Commit), and scrubs `t0` and `dec_frame`.
- `cinnamon_clear(ctx)`: Clears both sub-contexts via `secoc_clear()` and `aes_ctr_clear()`.

## Execution Flows

### Setup - `cinnamon_init()`

![Diagram](images/cinnamon_init.png)

### Sender (TX) — `cinnamon_protect()`

![Diagram](images/cinnamon_protect.png)

### Receiver (RX) — `cinnamon_verify()`

![Diagram](images/cinnamon_verify.png)

## Interactive CINNAMON Pipeline Animation

> **[Launch Interactive CINNAMON Simulator](https://nimaipednekar.github.io/CAN_Security_Gateway/Nimai/AUTOSAR_SecOC_Cinnamon/code_docs/cinnamon_simulator.html)**
>
> *Offline copy:* Download and open `cinnamon_simulator.html` (in this folder) in any browser.
