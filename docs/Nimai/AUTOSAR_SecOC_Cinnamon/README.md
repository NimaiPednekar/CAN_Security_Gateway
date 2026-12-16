# AUTOSAR

**Sources**: \
[Vector - Learning AUTOSAR Course](https://elearning.vector.com/mod/page/view.php?id=437) \
[How CAN works in AUTOSAR](https://dbcutility.com/blog/autosar-can-stack) \
[SecOC explained: authenticated CAN messages with MACs and freshness values](https://dbcutility.com/blog/secoc-explained/) \
[AUTOSAR SecOC Specification](https://www.autosar.org/fileadmin/standards/R19-11/CP/AUTOSAR_SWS_SecureOnboardCommunication.pdf) \
[CINNAMON](https://arxiv.org/pdf/2111.12026)

## Fundamentals

- Classic AUTOSAR decouples vehicle application logic from underlying ECU hardware by organizing software into three horizontal layers: Application Layer, Runtime Environment (RTE), and Basic Software (BSW).

- Software Components (SW-Cs) implement application functionality and communicate hardware-independently over the conceptual Virtual Function Bus (VFB).

- At ECU integration time, the VFB is realized on each microcontroller via a generated, ECU-specific RTE paired with a configured BSW stack, enabling SW-C reuse across different MCUs.

- **AUTOSAR 3-Layer ECU Model:**

  ![AUTOSAR Layered Architecture](images/AUTOSAR_Layers.png)

    - Application Layer: Contains hardware-independent Software Components (SW-Cs).
    
    - Runtime Environment (RTE): Middleware generated per ECU that manages communication between SW-Cs and routes calls from SW-Cs down to BSW services.
    
    - Basic Software (BSW): Standardized infrastructure divided into three horizontal sublayers plus one vertical extension:
    
        - Service Layer: High-level ECU services including the real-time Operating System (OS), system/state management, diagnostics (UDS/DEM), non-volatile memory management (NvM), and network communication (COM, SecOC).

        - ECU Abstraction Layer (ECUAL): Provides a hardware-independent API to upper layers, hiding whether peripherals are internal to the MCU or external chips on the PCB (e.g., external CAN transceivers).

        - Microcontroller Abstraction Layer (MCAL): Lowest BSW layer, contains silicon-specific drivers with direct register access to internal MCU peripherals (CAN controller, timers, flash, SPI/GPIO).

        - Complex Device Drivers (CDD — Vertical Extension): Spans vertically from microcontroller hardware directly to the RTE, bypassing standard BSW modules to handle strict real-time constraints or non-standard peripherals.

- **Interface Definitions in AUTOSAR:**

  1) AUTOSAR Interface: Generic port-based interface generated for SW-Cs and realized by the RTE.
    connects SW-Cs to each other or to ECU firmware (IoHwAb, CDDs).

  2) Standardized AUTOSAR Interface: Predefined AUTOSAR interface allowing SW-Cs to access standardized BSW Service Layer 
  modules (such as ECU State Manager or Diagnostic Event Manager).
  
  3) Standardized Interface: Predefined C-language API specified by AUTOSAR for direct calls between BSW modules, between the RTE and OS, or between the RTE and BSW communication modules (COM).

## Basic Software Responsibilities Beyond Communication

- Internal ECU Services: Beyond bus communication, BSW standardizes ECU state management, watchdog supervision, UDS diagnostics, the real-time OS, and Non-Volatile Memory (NvM)—which production ECUs use to persist symmetric keys (K_AUTH, K_ENC) and monotonic Freshness Values across ignition cycles.

- Silicon Vendor Role: Semiconductor manufacturers typically supply the hardware-dependent MCAL drivers, shifting low-level peripheral integration from Tier-1 ECU suppliers to chip vendors and BSW stack providers.


## AUTOSAR CAN & Crypto Stacks

In Classic AUTOSAR (R4.3.0+), securing a CAN frame requires two vertical BSW stacks working together: the **Communication Stack** (signal-to-frame packing) and the **Crypto Stack** (standardized AES primitives).

### AUTOSAR CAN Communication Stack

The CAN Communication Stack moves data from application signals down to differential voltage levels on the physical bus (CAN_H / CAN_L).

- **Protocol Data Unit (PDU) Hierarchy:**

  ![PDU Hierarchy](images/PDU-Hierarchy.png)

- **Core Modules (TX / RX Data Path):**

  - COM (Communication): Packs application signals into an Authentic I-PDU on TX (applying bit offsets, byte order, and periodic/event triggers) and unpacks signals on RX (handling timeouts and fallback values).

  - PduR (PDU Router): Static routing switch that forwards PDUs between COM, SecOC, CanIf, and CanTp (or across buses in a gateway ECU) without modifying payload bytes.

  - SecOC (Secure Onboard Communication): Intercepts the Authentic I-PDU from PduR, calls CSM to compute a truncated CMAC and append a Freshness Value (extended by CINNAMON to also apply AES-CTR encryption), and outputs a Secured I-PDU.

  - CanIf (CAN Interface — ECUAL): Abstracts one or more CAN controllers; maps each PDU to a CAN_ID and TX mailbox on send, and filters incoming frames by CAN_ID and DLC on receive.

  - Can (CanDrv — MCAL): Microcontroller-specific driver that configures CAN bit timing, writes controller registers, and services TX/RX interrupts.

  - CanTrcv (CAN Transceiver Driver — ECUAL): Manages external transceiver operating modes (Normal, Standby, Sleep) and bus wake-up events.

- Auxiliary CAN Modules (Control & Diagnostics):
  - CanTp & Dcm: Segment and reassemble multi-frame UDS diagnostic messages (Tester -> CanDrv -> CanIf -> CanTp -> PduR -> Dcm), bypassing COM.
  - CanSM, CanNm, ComM: Handle bus-off error recovery (CanSM), coordinated network sleep/wake-up (CanNm), and channel communication state (ComM).

### AUTOSAR Crypto Stack

Introduced in **AUTOSAR 4.3.0**, the 3-layer Crypto Stack decouples security consumers (such as SecOC or Dcm) from whether cryptography runs in pure C firmware or inside a Hardware Security Module (HSM):

- **Crypto Service Manager (CSM — Service Layer):**
  - Exposes standardized C APIs to upper BSW modules (Csm_MacGenerate(), Csm_MacVerify(), Csm_Encrypt(), Csm_Decrypt()).
  - Queues and dispatches Crypto Jobs (synchronous blocking calls or asynchronous callbacks) and references keys via abstract keyId handles rather than raw pointers.
  - Paired with KeyM (Key Manager) for key provisioning, storage updates, and certificate management.

- Crypto Interface (CryIf — ECUAL):
  - Uniform hardware-abstraction layer sitting below CSM.
  - Routes crypto jobs and maps CSM key IDs to underlying Crypto Drivers (e.g., routing AES-CMAC to a hardware accelerator while routing asymmetric checks to a software driver).

- Crypto Driver (Crypto / CryptoDrv — MCAL):
  - Lowest layer of the Crypto Stack; executes the mathematical primitives (AES-128, CMAC, CTR, SHA-256) in software or interfaces directly with on-chip crypto hardware registers/HSM mailboxes.
  - Manages internal key elements (CRYPTO_KE_CIPHER_KEY, CRYPTO_KE_CIPHER_IV) and persists non-volatile key material via NvM.

---

# AUTOSAR SecOC (Secure Onboard Communication)

## Purpose and Threat boundaries
- Classic CAN 2.0 frames have no source address, sequence counter, or cryptographic signature - any node connected to CANH/CANL can spoof an arbitrary CAN_ID or replay recorded frames. AUTOSAR SecOC secures PDU-level communication between the application (COM) and the CAN interface (CanIf)

- Authenticity: Confirms the frame originated from an ECU holding the shared symmetric key (K_AUTH).
- Integrity: Detects even a 1-bit modification across the CAN_ID, payload, or counter.
- Freshness (Anti-Replay): Rejects valid frames captured earlier and re-injected onto the bus.
- **What SecOC does not provide ?**: 
    - No Confidentiality: The Authentic I-PDU travels in plaintext—any passive listener can still decode signal values on the bus.

    - No Compromised-ECU Protection: Cannot stop a legitimate ECU whose secret key has been extracted.

    - No Availability / DoS Protection: Cannot prevent physical bus flooding or dominant-bit jamming.

![Diagram](images/SecOC_BSW.png) \
[Page 8 of AUTOSAR SecOC Specification]

## SecOC Terminology and Profile 1 Format
- Authentic I-PDU: The original, unprotected application payload packed by COM before security processing.

- Secured I-PDU: The protected PDU transmitted on the bus, combining the Authentic I-PDU with a truncated Freshness Value and truncated MAC.

- Data ID (SecOCDataId): A unique 16-bit identifier assigned per message type and included inside the MAC calculation (never sent on the wire) so an attacker cannot transplant a valid MAC from one CAN_ID onto another CAN_ID.

- Freshness Value (FV) & Freshness Manager (FvM): A synchronized monotonic counter incremented by 1 for each transmitted frame.

Because a full 128-bit AES-CMAC tag (16 bytes) and 64-bit Freshness Value (8 bytes) cannot fit inside an 8-byte Classic CAN frame, AUTOSAR Profile 1 (24Bit-CMAC-8Bit-FV) truncates the MAC to its 24 most significant bits (3 bytes) and the Freshness Value to its 8 least significant bits (1 byte), leaving 4 bytes for application data:

![Diagram](images/SecOC_Profile_1.png)

- The 24 bit value of MAC provides security to the CAN transmission. An attacker has a 1 in 2<sup>24</sup> chance of guessing a valid tag per attempt. Before the tag is guessed however, several MAC verification failure alerts will be triggered in the other nodes.
- There is another Profile called Profile-2 defined in the SecOC specification (24Bit-CMAC-No-FV). This omits Trunc_FV, leaving messages vulnerable to replay attacks.

## DataToAuthenticator and Freshness Value Logic 

- Both sender and receiver construct the same 16-byte Big-Endian buffer (DataToAuthenticator) and compute AES-128-CMAC using K_AUTH.

![Diagram](images/DataToAuthenticator.png)

- Binding CAN_ID and all 64 bits of Full_FV inside DataToAuthenticator authenticates both values even though neither is sent in full inside the 8-byte payload.

### SecOC Flow Diagram
![Diagram](images/SecOC_Flow.png) \
[Page 29 of AUTOSAR SecOC Specification]

**How the SecOC Flow Diagram Works?** 
- The diagram splits secure CAN communication into two halves—locking the message on the Sender and checking it on the Receiver:
    - Sender Side:
        1) Grab the data and counter: The sender starts with the raw message (PDU + its CAN_ID / Data ID) and reads its internal Monotonic counter (CNT, a counter that only ever counts up by 1).
        2) MAC generation: It feeds the message data, the full CNT, and the shared Secret key K into the AES-CMAC algorithm to produce a full MAC (128 Bit) stamp.
        3) Shrink to fit CAN (Truncation): Because an 8-byte CAN frame has almost no spare space, the sender chops both CNT (down to 1 byte) and MAC (down to 3 bytes) and glues them onto the end of the PDU before putting the frame on the wire.

    - Receiver Side:
        1) Rebuild the full counter (Monotonic counter sync): The receiver pulls the 1-byte counter out of the incoming frame, compares it with its own Last rcv. counter, and rebuilds what the full 64-bit CNT must be.
        2) Re-run the math (MAC verification): The receiver feeds the received PDU (plus CAN_ID), the rebuilt CNT, and the same Secret key K into AES-CMAC to calculate what the MAC should be, and compares it against the 3-byte MAC inside the frame.
        3) Pass or drop (OK / NOK): If the two MACs match (OK), the frame is genuine and gets passed up to the application; if even one bit is wrong (NOK), the frame is thrown away.

### Freshness Value Rollover and Verify-Before-Commit

- Think of the Freshness Value like a car odometer that counts every message ever sent (0, 1, 2, 3...). We use a huge 64-bit counter (8 bytes) in memory so it never runs out of numbers, but a Classic CAN frame only has 8 bytes total. We cannot waste all 8 bytes just on a counter—so we only send the very last digit (1 byte, which counts from 0 to 255) on the wire, and let the receiver keep track of the bigger digits in its own memory (Stored_FV).

- When a new frame arrives with a 1-byte counter (Rx_Trunc_FV), the receiver figures out the full number using three simple rules:

    1) **Normal Step Forward (New byte > Last byte):**
        - Example: The last message you accepted had counter 5, and the new message has 6 (or 8, if messages 6 and 7 were lost on the bus).
        - Since 8 is bigger than 5, the counter simply moved forward in the same 0–255 lap. The receiver swaps the last byte of its saved counter from 5 to 8 as its guess (Candidate_FV).
        - Candidate_FV = (Stored_FV & ~0xFFULL) | Rx_Trunc_FV;
    
    2) **Wraparound / Rollover (New byte <= Last byte):**
        - Example: The last message you accepted was 255 (0xFF). Because 1 byte cannot hold the number 256, the sender's 1-byte counter rolls back over to 0 (0x00)—just like a clock going from 1:59 to 2:00 means the hour went up by 1.

        - Whenever the receiver sees a new byte that is smaller than or equal to the old byte (0 <= 255), it knows one full lap of 256 messages finished. It adds 256 (+ 0x100) to its big saved counter and attaches the new byte 0.

        - Candidate_FV = ((Stored_FV & ~0xFFULL) + 0x100ULL) | Rx_Trunc_FV;

    3) **Check the MAC Before Saving ("Verify-Before-Commit"):**
        - The receiver treats that rebuilt counter as a temporary guess (Candidate_FV)—it does not update its saved counter yet.

        - It computes the AES-CMAC tag using that guess:

            - Tag matches (OK): The message is legit. Now the receiver overwrites its saved counter (Stored_FV = Candidate_FV) and accepts the payload.

            - Tag fails (NOK): The message is fake or corrupted. The receiver deletes the frame and leaves Stored_FV untouched.

        - This automatically blocks replay attacks: Suppose the receiver is at counter 6, and a hacker replays an old recorded message with counter 5. Because 5 <= 6, Rule 2 makes the receiver assume the counter wrapped around to the next lap (256 + 5 = 261). The receiver checks the MAC using 261, which will never match the old message's MAC (which was made with 5)—so the replay is rejected and the receiver's counter stays safe at 6.

---

# CINNAMON

## What and Why?
- Confidential, INtegral aNd Authentic on-board coMmunicatiON.
- The Problem it solves: Standard AUTOSAR SecOC proves who sent a CAN frame and ensures it wasn't altered or replayed, but the data bytes travel in plain text. Anyone can sniff out the data.
- It keeps SecOC's authentication and freshness checks intact and adds symmetric encryption (K_ENC) so passive sniffers see only encrypted data.

## How CINNAMON Works

### Block Diagram
![Diagram](images/CINNAMON_BD.png) \
[Page 4 of CINNAMON Research Paper]

- Cinnamon sits inside the Communication Services layer of Classic AUTOSAR, acting as an outer wrapper around the standard SecOC Module.
- On one side, it talks to PduR (PDU Router) to receive outgoing CAN frames and send secured frames down to CanIf.
- On the other side, it talks to CSM (Crypto Service Manager) - passing authentication jobs to SecOC's K_AUTH key and encryption/decryption jobs to CINNAMON's K_ENC key.

**CINNAMON Secured CAN Data Field:** \
![Diagram](images/CINNAMON_Field.png) \
[Page 6 of CINNAMON Research Paper]

- Data locked with symmetric encryption so the payload and tag are unreadable.
- In the paper's full-encryption profile, all 8 bytes are encrypted when sender and receiver maintain counters out-of-band.
- We could encrypt the first 7 bytes [4B Payload || 3B Trunc_MAC] and leave the 1-byte Trunc_FV unencrypted in byte 7.
- This lets the receiver read Trunc_FV right off the wire to rebuild the 64-bit counter before generating the decryption keystream - and if an attacker flips even 1 bit in Trunc_FV, the receiver derives the wrong keystream and fails MAC verification anyway.

![Diagram](images/Proposed_CINNAMON_Frame.png)

## MAC-Then-Encrypt and AES-CTR

- CINNAMON uses 2 steps called MAC-Then-Encrypt (C = ENC(K<sub>ENC</sub>, v || t))
- Can be thought of as signing a letter first and then locking it inside an envelope.

1) **Step 1 - Sign First (K_AUTH + AES-CMAC):**
    - Before hiding anything, the sender calculates the 3-byte Trunc_MAC over the plaintext payload ([CAN_ID || Plaintext_Payload || Full_FV]).

2) **Step 2 - Lock in an Envelope (K_ENC + AES_CTR):**
    - The sender glues the 4-byte Plaintext_Payload and 3-byte Trunc_MAC together into a 7-byte chunk and scrambles all 7 bytes using AES-128-CTR (Counter Mode).

- **Now why AES-CTR as opposed to AES-CBC?**
    - Standard block modes like AES-CBC force input data to be padded up to a multiple of 16 bytes, which would overflow an 8-byte Classic CAN frame.
    - AES-CTR turns AES into a stream cipher: AES encrypts a 16-byte counter block (T0) to create a 16-byte pseudorandom mask (keystream), takes the first 7 bytes of that mask, and XORs them with our 7 bytes of data. 7 bytes in = 7 bytes out (zero padding overhead).

- **WHat goes into the 16-byte Counter Block (T0)?** \
    Because CAN_ID + Full_FV produces a fresh, non-repeating combination for every message sent under K_ENC, one aes128_encrypt() call generates the entire 7-byte mask:

    ![Diagram](images/AES_CTR_T0.png)

## TX and RX Flow:

- Transmitter:
    1) Advance Counter: Increment Full_FV by 1.
    2) Compute MAC Stamp: Run AES-CMAC (K_AUTH) on [CAN_ID || Plaintext_Payload || Full_FV] and keep the top 3 bytes (Trunc_MAC).
    3) Generate Kaystream: Run aes encryption (K_ENC, T0) and take the first 7 bytes. (Keystream)
    4) Scramble and Send: XOR [Plaintext_Payload || Trunc_MAC] with Keystream to get Cipher_7B, put Full_FV & 0xFF into byte 7 (Trunc_FV), and transmit the 8-byte frame.

- Receiver:
    1) Rebuild counter guess: Read Rx_Trunc_FV from byte 7 and combine with Stored_FV (handling 255->0 wraparound) to get Candidate_FV.
    2) Unscramble: Build T0 using Candidate_FV, run aes encrypt (K_ENC, T0) to get the same 7-byte Keystream, and XOR with Cipher_7B to recover [Candidate_Payload || Rx_Trunc_MAC].
    3) Verify Stamp: Run AES-CMAC (K_AUTH) on [CAN_ID || Candidate_Payload || Candidate_FV] to compute Expected_MAC.
    4) Verify-Before-Commit: Compare Expected_MAC against Rx_Trunc_MAC.
        - Match(OK): Commit Stored_FV = Candidate_FV and pass Candidate_Payload up to the application.
        - Mismatch(NOK): Discard the frame and leave Stored_FV unchanged.

## Comparison of SecOC and CINNAMON

![Diagram](images/SecOC_VS_CINNAMON.png)

---

# Example 

- CAN Message ID (CAN_ID): 0x00000123 (Standard 11-bit ID, zero-extended for inputting into crypto).
- Application Payload (4 Bytes): DE AD BE EF.
- Synchronised 64-bit Freshness Value (Full_FV): Both Node A and Node B currently hold 41 (0x0000000000000029).
- Pre-Shared Symmetric Keys:
    - K_AUTH (128-bit authentication key for AES-CMAC).
    - K_ENC (128-bit Confidentiality key for AES-CTR - used in CINNAMON only).

## Path A: SecOC Flow 

### Transmitter

1. Application and Counter update
    - Application packs DE AD BE EF into the 4-byte Authentic I-PDU.
    - Node A increments its monotonic Freshness Value by 1: \
        Full_FV = 42 (0x000000000000002A)

2. Assemble 16-byte DataToAuthenticator (Big-Endian):
    - Binds CAN_ID, Payload, and all 64-bits of Full_FV into one 16-byte block. \
        
        Bytes 0-3 (CAN_ID)   : 00 00 01 23 \
        Bytes 4-7 (Payload)  : DE AD BE EF \
        Bytes 8-15 (Full_FV) : 00 00 00 00 00 00 00 2A 

3. Compute and Truncate MAC 
    - Runs single-block AES-128-CMAC(K_AUTH, DataToAuthenticator) -> 9A 4F 1C 88 ...
    - Truncates to the 24 most significant bits (3 bytes): Trunc_MAC = 9A 4F 1C 
    - Truncates Full_FV to its 8 least significant bits (1 byte): Trunc_FV = 2A 

4. Build 8-Byte Secured CAN Frame and Transmit \
    Byte Index : [0] [1] [2] [3] | [4] [5] [6] | [7] \
    Bytes      : DE  AD  BE  EF  | 9A  4F  1C  | 2A  \
    Field      : Payload (4B)    | Trunc_MAC   | Trunc_FV

### Receiver 

1. Receive L-PDU: Receives CAN_ID = 0x123, DLC = 8, data DE AD BE EF 9A 4F 1C 2A.

2. Reconstruct Candidate_FV:
    - Node B's Stored_FV is 41 (Prev_Trunc_FV = 0x29), and incoming Rx_Trunc_FV = 0x2A.

    - Since 0x2A > 0x29, normal forward progression applies: \
      Candidate_FV = (0x0000000000000029 & ~0xFFULL) | 0x2A = 0x000000000000002A (42).

3. Verify CMAC Before Committing:
    
    - Rebuilds DataToAuthenticator using 0x00000123, received payload DE AD BE EF, and Candidate_FV = 42.
    - Computes Expected_MAC = 9A 4F 1C.
    - Matches received 9A 4F 1C (OK) -> commits Stored_FV = 42 and delivers DE AD BE EF to the application.

## Path B: CINNAMON Flow 

### Transmitter:

1. Steps 1-3 identical to SecOC: 
    - Increments Full_FV = 42 (0x2A) and computes Trunc_MAC = 9A 4F 1C over the plaintext payload DE AD BE EF (MAC-then-Encrypt).

2. Construct 16-Byte AES-CTR Counter Block T0 (Big-Endian): \
    Bytes 0-3 (CAN_ID)      : 00 00 01 23 \
    Bytes 4-11 (Full_FV)    : 00 00 00 00 00 00 00 2A \
    Bytes 12-15 (Block Ctr) : 00 00 00 00

3. Generate Keystream & XOR Encrypt 
    - Runs AES-128-Encrypt(K_ENC, T0) and takes the first 7 bytes: \
        Keystream = 51 C2 09 74 E3 11 8B ...

    - XORs the 7-byte [Plaintext_Payload || Trunc_MAC] with Keystream: \
        Plaintext 0-6    : DE AD BE EF  9A 4F 1C \
        XOR Keystream    : 51 C2 09 74  E3 11 8B \
        Ciphertext 0-6   : 8F 6F B7 9B  79 5E 97

4. Build 8-Byte CINNAMON Frame & Transmit 
    - Leaves Trunc_FV (2A) in plaintext at byte [7] so Node B can derive T0: \
        Byte Index :  [0] [1] [2] [3] | [4] [5] [6] | [7] \
        Bytes      :   8F  6F  B7  9B |  79  5E  97 |  2A \
        Field      :   Cipher_Payload | Cipher_MAC  | Trunc_FV (Plaintext)

### Receiver: 

1. Receive L-PDU (bxCAN / HAL_CAN RX FIFO) & Reconstruct Candidate_FV: Reads Rx_Trunc_FV = 0x2A from byte [7] -> Candidate_FV = 42.

2. Decrypt Bytes [0..6]: Builds T0 with Candidate_FV = 42, runs AES-128-Encrypt(K_ENC, T0) to regenerate Keystream = 51 C2 09 74 E3 11 8B, and XORs with 8F 6F B7 9B 79 5E 97 to recover: \
    Candidate_Payload = DE AD BE EF \
    Rx_Trunc_MAC = 9A 4F 1C

3. Verify CMAC & Commit:
    - Computes Expected_MAC = CMAC(K_AUTH, 0x00000123 || DE AD BE EF || 42) \
        [0-2] = 9A 4F 1C.
    - Matches Rx_Trunc_MAC (OK) -> commits Stored_FV = 42 and passes DE AD BE EF to the application.

