# Interfacing of LEDs, Buzzer, SPDT Switch and Limit Switch

## 1. GPIO
GPIO means General Purpose Input Output. Every GPIO pin can work in 4 modes. The mode is selected by 2 bits in the MODER register.

| MODER bits | Mode |
|------------|------|
| 00 | Input |
| 01 | General purpose output |
| 10 | Alternate function (connected to peripherals) |
| 11 | Analog (connected to analog parts like ADC) |

### Ports and pins

- Pins are grouped into ports: PA, PB, ... PI.
- Each port has 16 pins (0 to 15). So PB3 means port B, pin 3.
- Each port has four 32-bit configuration registers:
  - GPIOx_MODER : input / output / alternate function / analog
  - GPIOx_OTYPER : push-pull or open-drain
  - GPIOx_OSPEEDR : output speed
  - GPIOx_PUPDR : pull-up or pull-down
- Two 32-bit data registers:
  - GPIOx_IDR : read the input values
  - GPIOx_ODR : read/write the output values
- One 32-bit set/reset register: GPIOx_BSRR
- One 32-bit locking register: GPIOx_LCKR (locks the pin configuration)
- Two 32-bit alternate function registers: GPIOx_AFRL and GPIOx_AFRH

###  config registers

*OTYPER - output type*

| Bit | Type |
|-----|------|
| 0 | push-pull |
| 1 | open-drain |

*PUPDR - pull configuration*

| Bits | Configuration |
|------|---------------|
| 00 | no pull |
| 01 | pull-up |
| 10 | pull-down |
| 11 | reserved |

*OSPEEDR - output speed*

| Bits | Speed |
|------|-------|
| 00 | low |
| 01 | medium |
| 10 | high |
| 11 | very high |


For registers that use 2 bits per pin, pin n uses bits 2n and 2n+1.
Example: pin 12 uses bits 24 and 25.
So MODER looks like this:

bit:  
| 31 30 | 29 28 | 27 26 | 25 24 | 23 22 | 21 20 | 19 18 | 17 16 | 15 14 | 13 12 | 11 10 | 9 8 | 7 6 | 5 4 | 3 2 | 1 0 |
|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-------|-----|-----|-----|-----|-----|
| pin15 | pin14 | pin13 | pin12 | pin11 | pin10 | pin9  | pin8  | pin7  | pin6  | pin5  | pin4 | pin3 | pin2 | pin1 | pin0 |

## 2. How to configure a GPIO pin

1. Enable the clock of the port (RCC->AHB1ENR)
2. Set the mode (MODER)
3. Set the type and pull (OTYPER, PUPDR)
4. Use the pin (ODR or BSRR for output, IDR for input)

*Why clock first?*
In STM32 every peripheral is OFF after reset to save power. If we don't enable the clock of the port, writing to its registers does nothing.

*Port clock bits in RCC->AHB1ENR*

| Port | Bit |
|------|-----|
| GPIOA | 0 |
| GPIOB | 1 |
| GPIOC | 2 |
| GPIOD | 3 |

*Always clear the bits first, then set them.*

Example for PB0 as output:

GPIOB->MODER &= ~(3 << 0);   // clear bits 1:0

GPIOB->MODER |=  (1 << 0);   // write 01 = output

## 3. Alternate function

- Each GPIO pin can connect to different peripherals through a multiplexer.
- Only one alternate function can be selected for a pin at a time.
- Each pin supports AF0 to AF15.
  - GPIOx_AFRL selects the AF for pins 0 to 7
  - GPIOx_AFRH selects the AF for pins 8 to 15
- 4 bits are used per pin: 0000 = AF0, 0001 = AF1 ... 1111 = AF15

## 4. BSRR

BSRR is used to set or reset a pin in one step (atomic), so we don't have to read-modify-write the ODR.
- Lower 16 bits: writing 1 sets the matching ODR bit to 1
- Upper 16 bits: writing 1 resets the matching ODR bit to 0

Example:

GPIOD->BSRR = (1U << 12);   // PD12 high
GPIOD->BSRR = (1U << 28);   // PD12 low  (12 + 16 = 28)


## 5. Register details

### GPIOx_MODER (for modes)
- Address offset: 0x00
- Reset values:
  - Port A: 0xA800 0000
  - Port B: 0x0000 0280
  - Others: 0x0000 0000
- Uses bits 0 to 31

### GPIOx_OTYPER (type register)
- Address offset: 0x04
- Reset value: 0x0000 0000
- Uses bits 0 to 15
- 0 = push-pull, 1 = open-drain

### GPIOx_OSPEEDR (speed register)
- Address offset: 0x08
- Reset values:
  - Port A: 0x0C00 0000
  - Port B: 0x0000 00C0
  - Others: 0x0000 0000
- Uses bits 0 to 31

### GPIOx_PUPDR (pull-up / pull-down register)
- Address offset: 0x0C
- Reset values:
  - Port A: 0x6400 0000
  - Port B: 0x0000 0100
  - Others: 0x0000 0000

### GPIOx_IDR (input data register)
- Offset: 0x10
- Uses bits 0 to 15
- Reset value: 0x0000 XXXX (depends on the pin levels)

### GPIOx_ODR (output data register)
- Offset: 0x14
- Reset value: 0x0000 0000
- For atomic set/reset, the ODR bits can be set and reset individually by writing to GPIOx_BSRR.

### GPIOx_LCKR
- Offset: 0x1C
- Reset value: 0x0000 0000
- Can only be accessed as a 32-bit word, read/write register.
- Used to lock the configuration of port bits when the correct write sequence is applied to bit 16.
- LCKR[16] is the lock key:
  - 0 = port config lock key not active
  - 1 = active, the register stays locked until an MCU reset or peripheral reset happens

### GPIOx_AFRL (alternate function low)
- Offset: 0x20
- Reset value: 0x0000 0000
- Pins 0 to 7

### GPIOx_AFRH (alternate function high)
- Offset: 0x24
- Reset value: 0x0000 0000
- Pins 8 to 15


## 6. LED

An LED is a diode, so current flows in only one direction. It needs a resistor in series. Without it too much current flows and the LED gets damaged.

**PB0 --> resistor (330 ohm) --> LED --> GND**

The board has 4 on-board LEDs:

| Colour | Pin |
|--------|-----|
| Green | PD12 |
| Orange | PD13 |
| Red | PD14 |
| Blue | PD15 |


## 7. Buzzer

- *Active buzzer*: has a small oscillator inside. We just give it DC voltage and it makes sound.
- *Passive buzzer*: needs a square wave (PWM) of some frequency to make sound.

The MCU pin can't give enough current for the buzzer, so use an NPN transistor (BC547) as a switch.


**+5V --> Buzzer --> Collector**
**PB2 --> Base (BC547 NPN)**
**Emitter --> GND**

- When PB2 is HIGH, the transistor turns on and the buzzer gets current.
- When PB2 is LOW, the buzzer is off.

## 8. SPDT switch

SPDT means Single Pole Double Throw. It has 3 terminals. It is an electrical switch that allows one common connection to connect to either of 2 different terminals.

- COM: common
- NC (normally closed): connected to COM when the switch is in normal position
- NO (normally open): connected to COM when the switch is activated

Connection:

- Throw A goes to 3.3V
- Throw B goes to GND
- COM goes to the MCU pin (PC1)

The pin is always connected to either 3.3V or GND, so it never floats. That's why there is no need for a pull-up here.

## 9. Limit switch

A limit switch is a micro switch with a lever. When something presses the lever, the contact changes. It goes back by itself when released. It has COM, NO and NC.

It is used to detect the position or movement of a machine or object.

**Connection:**
**3.3V --> internal pull-up inside MCU (enabled in PUPDR) --> PC0**

**PC0 --> NO terminal**

**COM --> GND**

- Not pressed: pin is pulled up to 3.3V, reads *1*
- Pressed: pin is connected to GND, reads *0*

NO vs NC
- NO (normally open) means no connection when not pressed.
- NC (normally closed) means connected when not pressed.

## 10. Interrupt

An interrupt is a signal that tells the CPU to stop the current task and execute the ISR. The CPU saves its work, runs a small function called the ISR, and then goes back to where it stopped.

```
main program
    |  <-- button pressed (interrupt)
CPU saves its state
    |
ISR runs
    |
CPU restores state
    |
main program continues
```

### Interrupt path for a pin (EXTI)

External interrupts are handled by EXTI (External Interrupt/Event Controller).


```
Pin (PC0)
   |
SYSCFG_EXTICR  -> chooses which port goes to EXTI line 0 (A, B, C ...)
   |
EXTI line 0
   |-- IMR   : interrupt mask (1 = enabled)
   |-- RTSR  : rising edge trigger
   |-- FTSR  : falling edge trigger
   |
EXTI_PR  -> pending bit becomes 1 when an edge is detected
   |
NVIC     -> enable interrupt and set priority
   |
CPU runs EXTI0_IRQHandler()
```
### Important points about EXTI

- There are 16 EXTI lines (0 to 15) for GPIO.
- Line number = pin number. So PA0, PB0 and PC0 all use EXTI line 0.
- Only one of them can cause the interrupt at a time. It is chosen by SYSCFG_EXTICR.
- Lines 0 to 4 have their own handlers: EXTI0_IRQHandler ... EXTI4_IRQHandler.
- The pending bit must be cleared inside the ISR. If it is not cleared, the ISR will run again    and again.
- The SYSCFG clock must be enabled (RCC->APB2ENR) before using SYSCFG_EXTICR.