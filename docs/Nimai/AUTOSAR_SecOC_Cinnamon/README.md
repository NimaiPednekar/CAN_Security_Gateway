# AUTOSAR

## Fundamentals

### Motivation
- Innovative vehicle functions are leading to a continual increase in complexity of the vehicle architecture.
- Requirements for development are often contradictory, for example, supporting driver assistance in driving manoeuvers while also improving fuel economy.
- In order to meet these requirements in future, a new technological approach is required.
- In 2003, automotive OEMs and suppliers joined together in the AUTOSAR initiative to work on this new approach.
- The AUTOSAR standard defined by the initiative forms the basis of future vehicle applications and helps bridge the boundaries between individual domains.

### AUTOSAR initiative

- AUTOSAR has the following goals: 
    - Ability to optimize the ECU network by flexible integration, relocation and exchange of functions.
    - Mastery over increasing product and process complexity.
    - Maintainability over entire product life cycles.
- AUTOSAR does not offer any capability of describing the functional behavior of a software component.

### AUTOSAR Concept

- Formally defined Software Components (SWCs) with clearly specified interfaces to the Basic Software (BSW) form one set of elements of the AUTOSAR architecture.
- The modules of the BSW provide fundamental standard services such as bus communications, memory management, IO access, system and diagnostic services.
- Another element of AUTOSAR is the runtime environment or RTE, which controls the connections between SWCs and from SWCs to the BSW.
- The Virtual Functional Bus (VFB) specified by AUTOSAR represents the conceptual foundation for communication between SWCs and for the use of BSW services.
- Since the entire communication of SWCs is based on the VFB, the SWCs are independent of the ECU hardware.
- This supports reuse of SWCs across projects and platforms.
- The VFB is implemented for a specific vehicle by supplying a specifically configured RTE in conjunction with a suitably configured BSW for each ECU.

### AUTOSAR Layer Model

![Diagram](images/AUTOSAR_Layers.png)

- AUTOSAR 3-Layer ECU architecture
    - Basic Software (BSW): Predefined modules divided into 3 sub layers:
        - Microcontroller Abstraction Layer (MCAL): Hardware-specific drivers for MCU memory, communication and I/O.
        - ECU Abstraction Layer (ECUAL): Provides uniform access to ECU functions (communication, memory, I/O), abstracting whether they are internal to the MCU or external peripherals.
        - Service Layer: Provides background services including the Operating System (OS), memory management, and network/bus communication services.
    - Additionally, there is another layer:
        - Complex Device Drivers (CDD): Vertical software block spanning across BSW layers that connects microcontroller hardware directly to the RTE, bypassing standard BSW modules to handle strict real-time constraints or non-standard peripherals.

### Interface Definitions in AUTOSAR

- AUTOSAR distinguishes between three types of interfaces:
    1) AUTOSAR Interface: Generic interface generated from Software Component (SW-C) ports and provided by the RTE; connects SW-Cs to each other or to ECU firmware (IoHwAb, Complex Drivers) for exchanging input/output data.
    2) Standardized AUTOSAR Interface: Predefined variant of an AUTOSAR interface specified by the standard; enables SW-Cs to access standardized BSW Service Layer modules (e.g., ECU State Manager, Diagnostic Event Manager).
    3) Standardized Interface: Predefined C-language API specified by the AUTOSAR standard; used for direct calls between BSW modules, between the RTE and the OS, or between the RTE and BSW modules like COM.

## AUTOSAR Methodology

### Development Phases

- AUTOSAR Methodology Overview: Standardizes the ECU software development workflow and data exchange between OEMs and Tier-1 suppliers using standardized AUTOSAR XML (ARXML) files.
- System Design: Defines Software Components (SW-Cs), distributes them across ECUs, and specifies network communication. Produces a System Description (ARXML), which is split into a specific ECU Extract of System Description for each ECU.
- ECU Development & Configuration: Configures only the required BSW modules and RTE settings to optimize ECU software, generating an ECU Configuration Description (ARXML) aligned with the ECU Extract.
- Code Generation: Automated code generators create or adapt the BSW modules and generate an ECU-specific RTE from the ECU Configuration Description.
- Independent Application Development: SW-C interfaces are specified in SWC Descriptions (ARXML), enabling SW-Cs to be implemented and tested independently and simplifying OEM/Tier-1 component integration.

### AUTOSAR Exchange Formats

- SWC Description (ARXML): Defines a single SWC's interfaces and resource requirements; serves as the specification for writing its C implementation.
- System Description (ARXML): Vehicle-wide blueprint created by the OEM defining functional SWCs, communication networks, and SWC-to-ECU allocation.
- System Extract & ECU Extract (ECUEX): ECU-specific subset sliced from the System Description by the OEM, replacing legacy .dbc, FIBEX, and .ldf files. In AUTOSAR 4.x, the System Extract is flattened into an ECUEX (atomic SWCs only), which the Tier-1 supplier extends with its own in-house SWCs.
- BSW Module Description (ARXML): Stack-vendor XML defining the data structures and configurable parameters of each BSW module.
- ECU Configuration Description (ECUC): Created by combining the ECUEX and BSW Module Descriptions; holds the configured BSW and RTE parameters fed into code generators to produce ECU-specific BSW and RTE C code.

## Basic Software and RTE

### Tasks of the Basic Software

- BSW Scope Beyond Communication: Although Software Components (SW-Cs) connect logically via the Virtual Function Bus (VFB) and physically through the RTE, Basic Software (BSW) handles far more than bus communication alone.
- Core Internal ECU Services: BSW standardizes internal ECU functions including ECU and communication-channel state management, diagnostic services (UDS/DEM), watchdog management, the Operating System (OS), Non-Volatile Memory (NVRAM) management, and standardized I/O.
- Silicon Vendor Role (MCAL): Semiconductor manufacturers typically supply the hardware-specific MCAL drivers (particularly for I/O), shifting low-level peripheral integration away from Tier-1 ECU suppliers to chip makers and BSW stack vendors (such as Vector's MICROSAR).

## AUTOSAR CAN and Crypto Stacks

- In Classic AUTOSAR (R4.3.0+), securing a CAN frame requires two vertical Basic Software (BSW) stacks working together: the Communication Stack (which packs signals into CAN frames) and the Crypto Stack (which provides standardized cryptographic primitives).

1) **AUTOSAR CAN Communication Stack**
  - The CAN Communication Stack moves data from high-level application signals down to differential voltage levels on the physical bus (CAN_H / CAN_L)
    
    - Protocol Data Unit (PDU) Hierarchy: \
    ![Diagram](images/PDU-Hierarchy.png)

    - Core Modules (TX/RX Data Path):
        - COM (Communication): Packs application signals into an Authentic I-PDU on TX (applying configured bit offsets, endianness, and periodic or event triggers) and unpacks signals on RX (handling message timeouts and fallback default values).
        - PduR (PDU Router): Static routing switch that forwards PDUs between COM, SecOC, CanIf, and CanTp (or across buses in a gateway ECU) without inspecting or modifying payload bytes.
        - SecOC (Secure Onboard Communication): Intercepts the Authentic I-PDU from PduR, queries CSM to compute a truncated CMAC and append a Freshness Value (extended by CINNAMON to also apply CTR encryption), and outputs a Secured I-PDU.
        - CanIf (CAN Interface — ECUAL): Abstracts one or more CAN controllers; maps each PDU to a CAN_ID and hardware TX mailbox on send, and filters incoming frames by CAN_ID and DLC on receive.
        - Can (CanDrv — MCAL): Microcontroller-specific driver that configures CAN bit timing, writes controller registers, and services TX/RX hardware interrupts.
        - CanTrcv (CAN Transceiver Driver — ECUAL): Manages external transceiver operating modes (Normal, Standby, Sleep) and bus wake-up events.

    - Auxillary CAN Modules (Control and Diagnostics):
        - CanTp & Dcm: Segment and reassemble multi-frame UDS diagnostic messages (Tester -> CanDrv -> CanIf -> CanTp -> PduR -> Dcm), bypassing COM.
        - CanSM, CanNm, ComM: Handle bus-off error recovery (CanSM), coordinated network sleep/wake-up (CanNm), and channel communication state (ComM)

2) **AUTOSAR Crypto Stack**

- Introduced in AUTOSAR 4.3.0, the 3-layer Crypto Stack decouples security consumers (such as SecOC or Dcm) from whether cryptography executes in pure C firmware or inside a dedicated Hardware Security Module (HSM).

    - Crypto Service Manager (CSM — Service Layer):

        - Exposes standardized C APIs to upper BSW modules (Csm_MacGenerate(), Csm_MacVerify(), Csm_Encrypt(), Csm_Decrypt()).

        - Queues and dispatches Crypto Jobs (configured as synchronous blocking calls or asynchronous interrupt-driven callbacks) and references keys by abstract keyId handles rather than raw byte pointers.

        - Paired with KeyM (Key Manager) for key provisioning, storage updates, and certificate handling.

    - Crypto Interface (CryIf — ECUAL):

        - Uniform hardware-abstraction layer sitting below CSM.

        - Routes crypto jobs and maps CSM key IDs to one or more underlying Crypto Drivers (e.g., routing AES-CMAC to a hardware accelerator while routing asymmetric verification to a software driver).

    - Crypto Driver (Crypto / CryptoDrv — MCAL):

        - Lowest layer of the Crypto Stack; executes the actual mathematical primitives (AES-128, CMAC, CTR, SHA-256) in software or communicates directly with on-chip cryptographic hardware registers/HSM mailboxes.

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

![Diagram](images/SecOC_BSW.png)

## Core SecOC Terminology and Profile 1 Format
- Authentic I-PDU: The original, unprotected application payload packed by COM before security processing.

- Secured I-PDU: The protected PDU transmitted on the bus, combining the Authentic I-PDU with a truncated Freshness Value and truncated MAC.

- Data ID (SecOCDataId): A unique 16-bit identifier assigned per message type and included inside the MAC calculation (never sent on the wire) so an attacker cannot transplant a valid MAC from one CAN_ID onto another CAN_ID.

- Freshness Value (FV) & Freshness Manager (FvM): A synchronized monotonic counter incremented by 1 for each transmitted frame.

Because a full 128-bit AES-CMAC tag (16 bytes) and 64-bit Freshness Value (8 bytes) cannot fit inside an 8-byte Classic CAN frame, AUTOSAR Profile 1 (24Bit-CMAC-8Bit-FV) truncates the MAC to its 24 most significant bits (3 bytes) and the Freshness Value to its 8 least significant bits (1 byte), leaving 4 bytes for application data:


