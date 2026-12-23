# CAN_Security_Gateway

A lightweight security project that protects automotive CAN bus messages from tampering, replay, and eavesdropping, built from scratch in C.

## Project Overview

- Cars use the CAN bus to let onboard components communicate with each other. Classic CAN was built for speed and reliability, not security. It sends messages in plain text with no built-in way to check who sent them, so anyone wired into the bus can read messages, change them, fake new ones or replay old ones.

- This project adds a security layer on top of standard 8-byte Classic CAN frames across **4** nodes:
    
    - Three STM32 Microcontrollers: Two STM32F407 Discovery Boards and one STM32F103RB Nucleo board running C with HAL bxCAN driver, the standalone crypto stack and the SecOC/CINNAMON security layer.

    - One BeagleBone Black: Connected through SocketCAN and running the dashboard to monitor, log and inspect raw traffic on the bus.

- There is an external node (ESP32) which acts as the attacker and is connected to the CAN bus through its TWAI CAN controller.

- The nodes link together over a CAN bus using 3.3V CAN transceivers (SN65HVD230). The project implements two automotive security modes on an ECUs:

    - AUTOSAR SecOC (Authentication): Attaches a short cryptographic tag and a message counter to every frame so the receiver can check whether a message is genuine, unchanged and fresh.

    - CINNAMON (Authentication and Encryption): Does everything SecOC does, and also encrypts the message content and authentication tag so anyone listening on the bus cannot read the actual data without the key.

### Security Comparison Across Modes 

- Normal CAN (Unsecured): An attacker can read the data, change or fake it, and replay old messages.

- AUTOSAR SecOC: An attacker can still read the data, while changed, faked or replayed messages are detected and rejected.

- CINNAMON: An attacker cannot read the actual data without the key because it is scrambled, while changed, faked or replayed messages are detected and rejected.

## Features

- Written from scratch in C: Standalone AES-128, AES-CTR (encryption) and AES-CMAC (authentication) modules with no heavy external libraries or dynamic memory allocation.

- Portable across legitimate ECUs: The same C source files compile on the STM32F407 boards and the STM32F103RB board.

- Fits standard CAN frames: Packs payload, authentication tag and freshness counter into standard 8-byte Classic CAN messages.

- Tamper Detection: Uses a 24-bit message authentication code (MAC) to help prevent attackers from guessing valid tags by measuring response speed.

- Replay Protection: Uses a freshness counter that only updates after a message passes verification, so old captures frames are discarded.

## Technology Used 

- Hardware (5 Nodes): Two STM32F407 Discovery boards, one STM32F103RB board, one ESP32-S3 board (attacker node), one BeagleBone Black and 3.3 V CAN transceivers (SN65HVD230).

- Languages and Software: C for the embedded crypto, firmware on the STM32 ECUs and ESP32, plus Python (SocketCAN and python-can) on the BeagleBone Black node.

- Protocols and Standards: Classic CAN (ISO 11898-1/2), AUTOSAR Classic SecOC, CINNAMON, NIST FIPS 197 (AES-128), NIST SP 800-38A (AES-CTR), and NIST SP 800-38B (AES-CMAC).

- Tools: GCC, STM32 HAL bxCAN drivers and STM32CubeIDE (for the STM32 ECUs), ESP-IDF TWAI driver (for the raw ESP32-S3 attacker node), SocketCAN with python-can (on the BeagleBone Black), and Git.

## Build Instructions 

## Link to Other Documents

- For High and Low level design, API details, Design Decisions and trade offs, refer [Technical_Design.md](Technical_Documentation/Technical_Design.md)

- For test cases, expected outputs and results, refer [Testing.md](Technical_Documentation/Testing.md)

- For debugging process, technical challenge and solutions, refer [Debugging.md](Technical_Documentation/Debugging.md)
