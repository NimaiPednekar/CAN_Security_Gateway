# CAN (Controller Area Network)

Sources: [FastBit MCU2](https://www.udemy.com/course/microcontroller-programming-stm32-timers-pwm-can-bus-protocol/?couponCode=UDEAFFHP352026), [STM32F407 Reference Manual](https://www.st.com/resource/en/reference_manual/rm0090-stm32f405415-stm32f407417-stm32f427437-and-stm32f429439-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)

- Developed in late 1980s by german company Robert Bosch for the automotive industry.
- Made to provide a reliable communication (in automotive especially) which is robust.
- Multi-Master serial communication.
- High-speed, high noise-immunity and error detection features.
- Speed upto 1Mbit/sec.
- ISO 11898 standard.

## CAN's most Attractive Features:

- Low cost.
- Extreme Robustness.
- High data transmission speeds (upto 1Mbit/s).
- Reliability through error detection and error handling.
- Automatic re-transmission of faulty messages (must be enabled though).
- **Functional Addressing** - Data messages do not contain source or destination addresses, 
  only identifiers relating to their function and or priority.

## Communication Features

- CAN is a broadcast type of communication.
- All devices can hear the transmission.
- No way to send data to a specific node.
- CAN standard defines a communication network that links all the nodes.
- There may or may not be a central node.
- Hot-pluggable.

## CAN Node 
![Diagram](images/CAN_Node.png)

CAN_TX and CAN_RX - Single ended signals that cannot be used for communication.
CANH and CANL - Differential Signals produced by the transceiver.

## Single Ended and Differential Signals
![Diagram](images/Single_Differential.png)

## Dominant and Recessive States in CAN
![Diagram](images/DR.png)

Logic 1: CANH = CANL = 2.5V [Recessive] \
Logic 0: CANH = 3.5V, CANL = 1.5V [Dominant]


| Node B \ Node A | **Dominant** | **Recessive** |
| :--- | :---: | :---: |
| **Dominant** | Dominant | Dominant |
| **Recessive** | Dominant | Recessive |

If Node A sends recessive and receives dominant, it knowa some other bus has control and backs off.

## CAN Message Types

### Data Frame

- Most common type.
- Used very frequently.
- A node uses this frame to send a message to other nodes on the CAN bus.

**Frame Format**

![Diagram](images/Data_Frame_Format.png)

- SOF [Start of Frame] [1 bit]:
  - Always a dominant bit.
  - Marks the start of transmission and synchronizes all nodes on bus.

- Arbitration Field [12 bits]:
  - Determines the priority of the message when two or more nodes are contending for the bus.
  - 11 bits followed by a RTR [Remote Transmission Request] bit which is dominant for data frame.
  - Lower the binary value, higher the priority.

- IDE [Identifier Extension Bit] [1 bit]:
    - Dominant for Standard CAN Frame with a 11-bit identifier.
    - Recessive for Extented CAN Frame with a 29-bit identifier.

- DLC [Data Length Code] [4 bits]:
    - Indicates size of payload in bytes. [0 - 8]

- Data Field [0 - 8 bytes]:
    - Carries the payload being transmitted.

- CRC Field [15 bit CRC Sequence + 1 bit CRC Delimiter]:
    - Error-checking checksum calculated from SOF to Data Field.

- ACK Field [1 bit ACK Slot + 1 bit ACK Delimiter]:
    - ACK Delimiter is always recessive.
    - If CRC is valid, ACK Slot bit is set to dominant.
    - If there is only one node on the bus, transmission happens repeatedly as there is no **receiving node** to set ACK to dominant.
    - ACK does not guarantee transmission is successfull between transmitter and intended receiver.

- EOF [End Of Frame] [7 bits]:
    - 7 recessive bits indicating end of frame.

- IFS [Inter Frame Spacing] [3 bits]:
    - Another 3 recessive bits.

### Remote Frame

- Used to implement request-response model.
- Used to get data from some other node.
- No data field in the frame.

## Standard CAN vs Extended CAN

- Standard CAN (Version 2.0A). Uses 11 bit identifier.
- Extended CAN (Version 2.0B). Uses 29 bit identifier.
- 2.0B controllers can send and receive messages in both formats.
- Cannot use 2.0A and 2.0B together as 2.0A will generate error.
- IDE bit is used to distinguish between standard/extended.

## Bus access from multiple nodes

- CAN is carrier-sense, multiple access protocol with collision detection and arbitration on message priority (CSMA/CD + AMP).
- CSMA means that each node ona a bus must wait for a prescribed period of inactivity before attempting to send a message.
- CD + AMP means that collisions are resolved through bit-wise arbitration.

## ST's bxCAN [basic extended] features

- 2 CAN Controllers - CAN1 and CAN2
- CAN1 is master bxCAN and CAN2 is slave.
- Both support CAN protocol version 2.0A, B.
- Bit rates upto 1Mbps.
- Three transmit mailboxes.
- Two receive FIFOs with three stages.
- 28 filter banks shared between CAN1 and CAN2.
- CAN2 has no direct access to SRAM.

## CAN Block Diagram
![Diagram](images/CAN_BD.png)

## bxCAN Test Modes

**1) Silent Mode**

![Diagram](images/CAN_Silent_Mode.png)

- TX line is internally looped back to RX.
- TX is held as recessive.
- Able to receive valid frames.
- Only listens and doesnt change bus state.
- Can be used as sniffer.

**2) Loop Back Mode**

![Diagram](images/CAN_LoopBack.png)

- bxCAN can transmit frames.
- Frames are looped back to RX.
- Will not listen, but just receives its own message.
- Provided for self test functions.

**3) Silent Loop Back Mode**

![Diagram](images/CAN_SilentLB.png)

- bxCAN controller is totally disconnected from the bus.
- It neither transmits nor listens to the bus.
- TX is internally looped back to the RX, hence receives its own messages.

## CAN Bit Timings Configuration

![Diagram](images/CAN_BitTiming.png)

- For timing purposes, each bit on the CAN bus is divided into four parts
    1) Synchronization segment.
    2) Propagation segment.
    3) Phase Segment 1
    4) Phase Segment 2 
- Width of these segments have to be adjusted properly to get desired bit rate on the CAN bus.
- Width of each segment is mentioned in terms of time quanta.
- Time quanta is the smallest time unit for all configuration values.
- To calculate bit timing, [Bit Time Calculation](http://www.bittiming.can-wiki.info/) can be used.
- If we increase the bit duration, transmission errors might reduce at the cost of bus throughput.
- Conversely, if we decrease the bit duration, bus throughput will increase at the cost of more transmission errors.

## bxCAN Transmission Block Diagram

![Diagram](images/CAN_TX_RX.png)

## bxCAN TX - Path

- Three transmit mailboxes are provided to the software for setting up messages.
- The transmission scheduler selects which mailbox has to be transmitted first.
- In order to transmit a message, the application must select one empty transmit mailbox, set up the identifier, the DLC and the data before requesting the transmission.
- Request Transmission by setting **TXRQ** bit in control register.
- Immediately after the **TXRQ** bit has been set, the mailbox enters pending state and waits to become the highest priority mailbox.
- As soon as the mailbox has the highest priority it will be scheduled for transmission.
- The transmission of the message of the scheduled mailbox will start (enter transmit state) when the CAN bus becomes idle.
- Once the mailbox has been successfully transmitted, it will become empty again.
- The hardware indicates a successfull transmission by setting the **RQCP** and **TXOK** bits in the **CAN_TSR** register.
- If the transmission fails, the cause is indicated by the **ALST** bit in the **CAN_TSR** register in case of an Arbitration lost or the **TERR** bit, in case of transmission error detection.

### Block Diagram
![Diagram](images/CAN_TX_BD.png)

- RQCP: Request Completed
- TXOK: Transmission OK
- TXRQ: Transmission mailbox request 
- ABRQ: Abort Request
- NART: No automatic retransmission 
- TME: Transmit Mailbox Empty

## bxCAN Operating Modes
![Diagram](images/CAN_Operating_Modes.png)

- After reset of MCU, mode needs to be moved from sleep -> initialization mode.
- When CAN peripheral is in initialization mode, it wont be receiving or transmitting anything.
- Need to take care of pins (refer block diagram) to actually move between modes.
- HAL_CAN_Start() moves the controller from initialization to normal mode.

## bxCAN RX - Path

- Two receive FIFOs are used by each CAN Controller to store the incoming messages.
- Three complete messages can be stored in each FIFO.
- The FIFOs are managed completely by hardware.

### Block Diagram
![Diagram](images/CAN_RX.png)

### RX Filtering

- The controller will read any frames it sees on the bus and hold them in a small FIFO memory. It will notify the host processor that this data is available which the processor will then read from the controller.
- The controller also contains a hardware filter mechanism that can be programmed to ignore and discard those CAN frames you do not want passed to the processor.
This saves processor overhead.
- Acceptance filtering is introduced to manage the frame reception.

### Acceptance Filtering

- There are 28 filter banks shared between Master bxCAN (CAN1) and slave bxCAN (CAN2).
- Each Filter Bank has 2, 32 bit associated filter registers.
- You can use filter banks to filter the incoming messages.

![Diagram](images/CAN_Filter_Banks.png)

For example, we can have these rules:

1) Accept frames only if first 3 msbs of the standard identifier are 1s e.g. 111xxxx
2) Accept frames only if first 3 msbs of the standard identifier are 0s and last 2 lsbs are 1s.
3) Accept frames only if standard identifier value exactly = 0x65D or 0x651
4) Accept only Request Frames.
5) Accept only Extended ID Frames.
6) Accept all frames.

**Mask Mode**

![Diagram](images/CAN_MaskMode.png)

- Register 1 acts as identifier register.
- Register 2 acts as mask register.
- Take first example, i.e, first 3 msbs should be 1s.
- Bit 31, 30, 29 of the mask and identifier registers will be set to 1.
- Then the corresponding bits of the incoming message will be compared against the bits of the identifier register.
- Only if they match, the message is allowed.
- For the second example, 3 msbs 0s and last 2 lsbs 1s, corresponding bits in mask register will be set to 1.
- In identifier register, 3 msbs will be set to 0 and 2 lsbs will be set to 1.

**List/ID Mode**

![Diagram](images/CAN_ListMode.png)

- Both Registers act as identifier register.
- Take exapmple 3, store 0x65D in identifier reg 1 and 0x651 in identifier reg 2.

## bxCAN Interrupts

When does bxCAN issue interrupts?
1) Transmit Request Completed.
2) Frame is received in RX FIFO 0.
3) Frame is received in RX FIFO 1.
4) During CAN status change or Error.

- Four interrupt vectors (IRQs) are dedicated to CAN1 and CAN2 individually.

![Diagram](images/CAN_Interrupts.png)
