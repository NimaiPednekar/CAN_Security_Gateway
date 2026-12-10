# Servo Motor Interfacing Using STM32F407

## 1. Introduction

A servo motor is an electromechanical device used to control angular position.

In this project, SG90 and MG995 servo motors are interfaced with the STM32F407 microcontroller using PWM (Pulse Width Modulation).

## 2. Objective

- Understand the working of servo motors.
- Understand GPIO configuration.
- Understand PWM generation.
- Select suitable GPIO pins for timer output.
- Configure GPIO and timer registers.
- Control servo motor position using PWM.
- Implement register-level programming.

## 3. Hardware Requirements

- STM32F407 Discovery Board
- SG90 Servo Motor
- MG995 Servo Motor
- External regulated power supply
- Jumper wires
- USB cable

## 4. Servo Motor Working

A servo motor uses PWM signals to control its angular position.

A typical servo uses:
- Frequency: 50 Hz
- Time period: 20 ms
- Pulse width: Approximately 1 ms to 2 ms

| Pulse Width | Approximate Position |
|---|---|
| 1000 us | 0° |
| 1500 us | 90° |
| 2000 us | 180° |

Actual position limits depend on the servo model.
## 5.Important Formulas

## 6. GPIO Configuration

Selected GPIO pin: PA6

Timer: TIM3  
Channel: TIM3_CH1  
Alternate Function: AF2

GPIO registers used:

- RCC_AHB1ENR
- GPIOA_MODER
- GPIOA_OTYPER
- GPIOA_OSPEEDR
- GPIOA_PUPDR
- GPIOA_AFRL

PA6 is configured in Alternate Function mode to connect the TIM3_CH1 output to the physical pin.

## 7. PWM Configuration

PWM is generated using the TIM3 timer peripheral.

- PWM Frequency: 50 Hz
- Time Period: 20 ms
- Prescaler (PSC): 15
- Auto Reload Register (ARR): 19999

Assumption: TIM3 clock frequency is 16 MHz.

## 8. Timer Registers

- PSC: Controls timer counting frequency.
- ARR: Controls PWM period.
- CCR1: Controls PWM pulse width.
- CCMR1: Configures PWM mode.
- CCER: Enables timer output.
- CR1: Controls timer operation.

## 9. Register-Level Programming

GPIO and timer peripherals are configured using STM32 CMSIS register access.

PWM Mode 1 is used to generate the required signal.

CCR1 is updated to change the servo position.

## 10. Circuit Connections

| STM32 / Power Supply | Servo |
|---|---|
| PA6 | Signal wire |
| External supply positive | VCC |
| External supply GND | GND |
| STM32 GND | Common GND |

## 11. Testing

## 12. SG90 and MG995 Comparison

## 13. Conclusion
