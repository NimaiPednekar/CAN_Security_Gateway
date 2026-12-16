# CAN
- CAN (Controller Area Network) is a serial bus broadcast type of communication protocal.
- Developed in late 1980s by german company Robert Bosch for the automotive industry.
- Made to provide a reliable communication (in automotive especially) which is robust.
- Multi-Master serial communication.
- High-speed, high noise-immunity and error detection features.
- Speed upto 1Mbit/sec.
- ISO 11898 standard.

## features of CAN
- Multi-master: any node can transmit when the bus is idle.
- Error handling capability.
- extreme robustness. 
- Message based: frames carry an identifier, receving node decides which message to accept.
- Broadcast: every node receives every frame.
- Two wires: CAN_H and CAN_L form a differential pair this makes CAN noise resistance.
- Speed: it supports speed up to 1 Mbit/s for classical CAN, over short buses (about 40 m).

## CAN bit levels (dominant and recessive)
| bit | name | CAN_H | CAN_L | difference |
| --- | --- | --- | --- | --- |
| 0 | dominant | 3.5V | 1.5V | 2V |
| 1 | recessive | 2.5V | 2.5V | 0V |

Dominant bit dominated the recessive bit and because of this the low value identifier always wins if two cans are ransmitting at the same time.

![diagram](images/can_bus.png)

here 120 ohms is called termination resistor. the value 120 ohms is beacuse it has to match the characteristic impedance of the can cable which is by standard 120 ohms, this matching is called impedance matching and prevents reflection of the signal.

CAN_H ( CAN high) is just the inversion or complement of CAN_L (CAN low).

![diagram](images/can_h_l.png)

## CAN data frame

![diagram](images/can_data_frame.png)

| FIELD | SIZE | MEANING |
| ----- | ---- | ------- |
| SOF | 1 | Marks the start of the frame. |
| Identifier | 11(standard) /29(extended)  | Message ID |
| RTR | 1 | used to select (0,data to send ) and (1,remote to receive) |
| IDE | 1 | length of identifier(0 for 11) and (1 for 29) |
| R | 1 | Reserved |
| DLC | 4 | describes the length of data or payload in bytes |
| DATA | 8 | carries the data |
| CRC | 15 | checking the error |
| CRC Delimiter | 1 | mark the end of CRC |
| ACK | 1 | confirms the valid reception |
| ACK Delimiter | 1 | end of the ACK bit |
| EOF | 7 | Marks the end of the frame |




## Arbitration
Node sends their Identifier bit by bit and read it back after every bit transfer . If a node sends recessive and reads dominanat then it will stop the data transfer and will try again . This is called arbitration.

| Node A/ Node B  |  dominant  |  recessive  |
|  ------ |  --------  |  --------  | 
|  dominant  |  dominant  |  dominant  |
|  recessive  |  dominant  |  recessive  |

because of this the identifier with low valu wins the arbitration and will always be transferd first.

![diagram](images/arbitration.png)

## Bit timming

![diagram](images/CAN_BitTiming.png)

CAN has no clock wire, so every node must use the same bit rate. Each bit is split into time quanta (tq):
- SYNC_SEG: 1 tq here the first edge of the is expected.
- PROP_SEG is programmable time quanta . It is used to compensate for signal delays across the network.
- BS1: phase segment 1. The bit is sampled at its end.
- BS2: phase segment 2.

All these bit should be adjusted properly to get the correct or desired CAN output.

## ST's bxCAN [basic extended] features

- 2 CAN Controllers - CAN1 and CAN2
- CAN1 is master bxCAN and CAN2 is slave.
- Both support CAN protocol version 2.0A, B.
- Bit rates upto 1Mbps.
- Three transmit mailboxes.
- Two receive FIFOs with three stages.
- 28 filter banks shared between CAN1 and CAN2.
- CAN2 has no direct access to SRAM.

## bxCAN test mode 

### **1. Silent mode**
- TX line is internally looped back to RX.
- TX is held as recessive.
- Able to receive valid frames.
- Only listens and doesnt change bus state.
- Can be used as sniffer.
![diagram](images/CAN_Silent_Mode.png)

### **2. loopback mode**
- bxCAN can transmit frames.
- Frames are looped back to RX.
- Will not listen, but just receives its own message.
- Provided for self test functions.
![diagram](images/CAN_LoopBack.png)

### **3. silent loopback mode**
- bxCAN controller is totally disconnected from the bus.
- It neither transmits nor listens to the bus.
- TX is internally looped back to the RX, hence receives its own messages.
![diagram](images/CAN_SilentLB.png)

## bxCAN Transmission Block Diagram
![diagram](images/CAN_TX_RX.png)

## bxCAN transmission path
- Three transmit mailboxes are provided to the software for setting up messages.
- The transmission scheduler selects which mailbox has to be transmitted first.
- In order to transmit a message, the application must select one empty transmit mailbox, set up the identifier, the DLC and the data before requesting the transmission.
- Request Transmission by setting TXRQ bit in control register.
- Immediately after the TXRQ bit has been set, the mailbox enters pending state and waits to become the highest priority mailbox.
- As soon as the mailbox has the highest priority it will be scheduled for transmission.
- The transmission of the message of the scheduled mailbox will start (enter transmit state) when the CAN bus becomes idle.
- Once the mailbox has been successfully transmitted, it will become empty again.
- The hardware indicates a successfull transmission by setting the RQCP and TXOK bits in the CAN_TSR register.
- If the transmission fails, the cause is indicated by the ALST bit in the CAN_TSR register in case of an Arbitration lost or the TERR bit, in case of transmission error detection.

![diagram](images/CAN_TX_BD.png)

- **RQCP**: Request Completed
- **TXOK**: Transmission OK
- **TXRQ**: Transmission mailbox request
- **ABRQ**: Abort Request
- **NART**: No automatic retransmission
- **TME**: Transmit Mailbox Empty

## bxCAN Operating Modes

- After an MCU reset, the CAN mode must be switched from sleep mode to initialization mode.
- While the CAN peripheral is in initialization mode, it cannot send or receive any messages.
- You must check the pin setup (as shown in the block diagram) so the mode changes actually work.
- HAL_CAN_Start() switches the controller from initialization mode to normal mode.

![diagram](images/CAN_Operating_Modes.png)

## bxCAN Rx-Path

- Each CAN controller uses two receive FIFOs to hold incoming messages.
- Each FIFO can store up to three full messages at a time.
- Hardware handles all FIFO management automatically.

### block diagram
![diagram](images/CAN_RX.png)

## Rx filtering

- The controller will read any frames it sees on the bus and hold them in a small FIFO memory.
- It will notigy the host processor that this data is available which the processort will then read from the controller.
- The controller also contains a hardware filter mechanism that can be programmed to ignore and discard those CAN frames you do not want passed to the processor. This saves processor overhead.
- Acceptance filtering is introduced to manage the frame reception.

### Acceptance filtering
- There are 28 filter banks shared between Master bxCAN (CAN1) and slave bxCAN (CAN2).
- Each Filter Bank has 2, 32 bit associated filter registers.
- You can use filter banks to filter the incoming message

**for example we have these reule for filtering**

- Accept frames only if first 3 msbs of the standard identifier are 1s e.g. 111xxxx
- Accept frames only if first 3 msbs of the standard identifier are 0s and last 2 lsbs are 1s.
- Accept frames only if standard identifier value exactly = 0x65D or 0x651
- Accept only Request Frames.
- Accept only Extended ID Frames.
- Accept all frames.

**Mask mode**
![diagram](images/CAN_MaskMode.png)

Register 1 works as the identifier registerand Register 2 works as the mask register.

In the first example:

- where the top 3 MSBs must be 1s bits ie. 31, 30, and 29 are set to 1 in both the mask and identifier registers.
- The matching bits of each incoming message are then checked against the identifier register bits.
- A message is accepted only when those checked bits match.

In the second example
- where the top 3 MSBs must be 0s and the bottom 2 LSBs must be 1s and these same bit positions are set to 1 in the mask register.
- In the identifier register, the top 3 MSBs are set to 0 and the bottom 2 LSBs are set to 1.

**list/ID mode**
![diagram](images/CAN_ListMode.png)
here both the register works as identifier 
**for example**
- take exapmple 3, store 0x65D in identifier reg 1 and 0x651 in identifier reg 2.

## bxCAN interrupts 

case for interrupt generation 
- Transmit Request Completed.
- Frame is received in RX FIFO 0.
- Frame is received in RX FIFO 1.
- During CAN status change or Error.

four IRQs have been given to both CAN1 and CAN2 separately
