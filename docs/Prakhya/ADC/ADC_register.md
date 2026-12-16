# ADC REGISTER FOR STM
ADC register are 32 bit register used for various operations . The registers should be written on word(32 bit) level, and reading access can be done by bytes (8 bits), half-word (16 bits), and a word(32 bits).

Lets go through different registers:

## ADC STATUS REGISTER(ADC_SR) 
	
	Address Off set : 0x0000000
	Reset value: 	    0x0000000
	
![Diagram](images/ADC_SR.png)

### BIT 5 : OVR overrun 
	set by software. It is done when the data is lost, this bit is set when DMA= 1 or EOCS =1.
	0: DISABLE
	1: ENABLE

### BIT 4 : STRT
	Regular channel conversion start bit. It is cleared by software.
	0: no regular conversion happening.
	1: regular conversion in process.

### BIT 3 : JSTRT
	injected channel conversion start bit. It is cleared by software.
	0: no injected group conversion happening.
	1: injected group conversion in process.

### BIT 2 : JEOC
	Injected channel end of conversion. This bit is set by hardware at the end of all the 
 	conversion in this group. Set by software
	0: conversion is not completed.
	1: conversion ended

### BIT 1 : EOC
	Regular channel end of conversion set by hardware and reset by software.
	0: conversion not complete (ECOS =0), or sequence is not complete (ECOS =1).
	1: conversion complete (ECOS =0), or sequence is complete (ECOS =1).

### BIT 0 : AWD analog watchdog
	this bit is set by hardware when the converted value crosses a threshold value that is       
	programmed in ADC_LTR and ADC_HTR registers. Cleared by software.
	0: no analog watchdog occurred.
	1: analog watchdog occurred.

## ADC CONTROL REGISTER 1 (ADC_CR1)
 	
	Address offset : 0x04
	Reset value : 0x00000000

![Diagram](images/ADC_CR1.png)

### Bit 26 OVRIE : Overrun interrupt enable
	set and cleared by software to enable/disable the Overrun interrupt.
	0: Overrun interrupt disabled
	   1: Overrun interrupt enabled. An interrupt is generated when the OVR bit is set.

### Bits (25:24) RES : Resolution
	written by software to select the resolution of the conversion.
	00: 12-bit (15 ADCCLK cycles)
	01: 10-bit (13 ADCCLK cycles)
	10: 8-bit (11 ADCCLK cycles)
	11: 6-bit (9 ADCCLK cycles)

### Bit 23 AWDEN : Analog watchdog enable on regular channels
	set and cleared by software.
	0: Analog watchdog disabled for  regular channels
	1: Analog watchdog enabled for regular channels

### Bit 22 JWDEN : Analog watchdog enable on injected channels
	Set and cleared by software.
	0: Analog watchdog disabled for injected channels
	1: Analog watchdog enabled for injected channels

### Bits 21:16 : Reserved

### Bits 15:13 DISCNUM : Discontinuous mode channel count
	written by software to set the number of regular channels to be converted
	in discontinuous mode, after receiving an external trigger.
	000: 1 channel
	001: 2 channels
	010: 3 channels
	011: 4 channels
	100: 5 channels
	101: 6 channels
	110: 3 channels
	111: 8 channels

### Bit 12 JDISCEN : Discontinuous mode on injected channels
	set and cleared by software to enable and disable discontinuous mode on the injected
	channels of a group.
	0: Discontinuous mode on injected channels disabled
	1: Discontinuous mode on injected channels enabled.

### Bit 11 DISCEN : Discontinuous mode on regular channels
	set and cleared by software to enable/disable Discontinuous mode on regular
	channels.
	0: Discontinuous mode on regular channels disabled
	1: Discontinuous mode on regular channels enabled

### Bit 10 JAUTO : Automatic injected group conversion
	set and cleared by software to enable/disable automatic injected group conversion after
	regular group conversion
	0: Automatic injected group conversion disabled
	1: Automatic injected group conversion enabled

### Bit 9 AWDSGL: Enable the watchdog on a single channel in scan mode
	set and cleared by software to enable/disable the analog watchdog on the 	channel selected 
	by AWDCH[4:0].
	0: Analog watchdog enabled on all channels
	1: Analog watchdog enabled on a single channel
### Bit 8 SCAN: Scan mode
	set and cleared by software to enable/disable the Scan mode. In Scan mode, the
	channel is selected through the ADC_SQRx or ADC_JSQRx registers and are converted.
	0: Scan mode disabled
	1: Scan mode enabled

### Bit 7 JEOCIE: Interrupt enable for injected channels
	set and cleared by software to enable/disable the end of conversion interrupt for
	injected channels.
	0: JEOC interrupt disabled
	1: JEOC interrupt enabled. An interrupt is generated when the JEOC bit is set.

### Bit 6 AWDIE: Analog watchdog interrupt enable
	set and cleared by software to enable/disable the analog watchdog interrupt.
	0: Analog watchdog interrupt disabled
	1: Analog watchdog interrupt enabled

### Bit 5 EOCIE: Interrupt enable for EOC
	This bit is set and cleared by software to enable/disable the end of conversion interrupt.
	0: EOC interrupt disabled
	1: EOC interrupt enabled. An interrupt is generated when the EOC bit is set.

### Bits 4:0 AWDCH: Analog watchdog channel select bits
	set and cleared by software. This select the channel to be protecyted by the analog watchdog.
	that is whether the channel should trigger AWD or not.
	

## ADC CONTROL REGISTER 2(ADC_CR2)
	Address offset : 0x08
	reset value :   0x00000000
	
![Diagram](images/ADC_CR2.png)

### Bit 31 : reserved.

### Bit 30 SWSTART: Start conversion of regular channels
	set by software to start conversion and cleared by hardware as the conversion starts.
	0: Reset state
	1: Starts conversion of regular channels

### Bits 29:28EXTEN: External trigger enable for regular channels
	set and cleared by software to select the external trigger polarity and enable the trigger of a
	regular group.
	00: Trigger detection disabled
	01: Trigger detection on the rising edge
	10: Trigger detection on the falling edge
	11: Trigger detection on both the rising and falling edges

### Bits 27:24 EXTSEL: External event select for regular group
	this selects the external event which is used to trigger the start of conversion of a regular 	
	group.
	0000: Timer 1 CC1 event
	0001: Timer 1 CC2 event
	0010: Timer 1 CC3 event
	0011: Timer 2 CC2 event
	0100: Timer 2 CC3 event
	0101: Timer 2 CC4 event
	0110: Timer 2 TRGO event
	0111: Timer 3 CC1 event
	1000: Timer 3 TRGO event
	1001: Timer 4 CC4 event
	1010: Timer 5 CC1 event
	1011: Timer 5 CC2 event
	1100: Timer 5 CC3 event
	1101: Timer 8 CC1 event
	1110: Timer 8 TRGO event
	1111: EXTI line11

### Bit 23:  Reserved

### Bit 22 JSWSTART: Start conversion of injected channels
	set by software and cleared by hardware as soon as the conversion starts.
	0: Reset state(no conversion is happening).
	1: Starts conversion of injected channels


### Bits 21:20 JEXTEN: External trigger enable for injected channels
	set and cleared by software. Used to select the external trigger polarity and enable
	the trigger of an injected group.
	00: Trigger detection disabled
	01: Trigger detection on the rising edge
	10: Trigger detection on the falling edge
	11: Trigger detection on both the rising and falling edges

### Bits 19:16 JEXTSEL : External event select for injected group
	this selects the external event which is used to trigger the start of conversion of an injected
	group.
	0000: Timer 1 CC4 event
	0001: Timer 1 TRGO event
	0010: Timer 2 CC1 event
	0011: Timer 2 TRGO event
	0100: Timer 3 CC2 event
	0101: Timer 3 CC4 event
	0110: Timer 4 CC1 event
	0111: Timer 4 CC2 event
	1000: Timer 4 CC3 event
	1001: Timer 4 TRGO event
	1010: Timer 5 CC4 event
	1011: Timer 5 TRGO event
	1100: Timer 8 CC2 event
	1101: Timer 8 CC3 event
	1110: Timer 8 CC4 event
	1111: EXTI line15

### Bits 15:12 Reserved

### Bit 11 ALIGN: Data alignment
	et and cleared by software.
	0: Right alignment
	1: Left alignment

### Bit 10 EOCS: End of conversion selection
	set and cleared by software.
	0: The EOC bit is set at the end of each sequence of regular conversions. Overrun detection
	is enabled only if DMA=1.
	1: The EOC bit is set at the end of each regular conversion. Overrun detection is enabled.

### Bit 9 DDS: DMA disable selection (for single ADC mode)
	set and cleared by software.
	0: No new DMA request is accepted after the last transfer (one shot)
	1: DMA requests are accepted as long as data are converted and DMA=1(circular)

### Bit 8 DMA: Direct memory access mode (for single ADC mode)
	set and cleared by software.
	0: DMA mode disabled
	1: DMA mode enabled

### Bits 7:2 Reserved

### Bit 1 CONT: Continuous conversion
	set and cleared by software, if set conversion happens continuously.
	0: Single conversion mode
	1: Continuous conversion mode

### Bit 0 ADON: A/D Converter ON / OFF
	0: disable ADC conversion.
	1: enable ADC conversion.

## ADC SAMPLE TIME REGISTER(ADC_SMPR1)
	Address offset: 0x0C
	Reset value :	0x00000000

![Diagram](images/ADC_SMPR1.png)

### Bits 31: 27 Reserved

### Bits 26:0 : Channel x sampling time selection
	These bits are set by software to select the sampling time individually for each channel.
	000: 3 cycles
	001: 15 cycles
	010: 28 cycles
	011: 56 cycles
	100: 84 cycles
	101: 112 cycles
	110: 144 cycles
	111: 480 cycles

## ADC SAMPLE TIME REGISTER(ADC_SMPR2)
	
	Address offset: 0x30
	Reset value : 0x00000000

![Diagram](images/ADC_SMPR2.png)

### Bits 31: 30 Reserved, must be kept at reset value.

### Bits 29:0 : Channel x sampling time selection
	These bits are set by software to select the sampling time individually for each channel.
	000: 3 cycles
	001: 15 cycles
	010: 28 cycles
	011: 56 cycles
	100: 84 cycles
	101: 112 cycles
	110: 144 cycles
	111: 480 cycles

## ADC REGULAR SEQUENCE REGISTER1 (ADC_SQR1)
	address offset : 0x2c
	reset value : 0x00000000

![Diagram](images/ADC_SQR1.png)

### Bits 31:24 Reserved

### Bits 23:20 L: Regular channel sequence length
	written by software to tell the total number of conversions in the regular
	channel conversion sequence.
	0000: 1 conversion
	0001: 2 conversions
And so on foe all 16 channels.

### Bit 18:15 SQ16: 16th conversion in regular sequence
	written by software with the channel number which will be at 16 position in the sequence
	similarly for all the present bits
	SQ15[4:0]: 15th conversion in regular sequence
	SQ14[4:0]: 14th conversion in regular sequence
	SQ13[4:0]: 13th conversion in regular sequence

## ADC REGULAR SEQUENCE REGISTER2 (ADC_SQR2)
	
	address offset: 0x30
	rest value : 0x00000000

![Diagram](images/ADC_SQR2.png)

### Bit 31:30 : reserved
	
Rest all the bit serves the same purpose as above 



## ADC REGULAR SEQUENCE REGISTER3 (ADC_SQR3)
	
	Address offset : 0x34
	reset value: 0x00000000

![Diagram](images/ADC_SQR3.png)

	Bit 31:30 : reserved

	Rest al the bit serves the same purpose as mentioned above .

## ADC INJECTED SEQUENCE REGISTER( ADC_JSQR) 

	address offset : 0x38
	reset value : 0x00000000

![Diagram](images/ADC_JSQR.png)

### Bits 31:22  Reserved

### Bits 21:20 JL: Injected sequence length
	written by software to determine the number of conversions in the injected channel conversion sequence.
	00: 1 conversion
	01: 2 conversions
	10: 3 conversions
	11: 4 conversions

All the below bits are written by software with the channel number for channel (0 to 18) to select the sequence number.

### Bits 19:15 JSQ4: 4th conversion in injected sequence
	
### Bits 14:10 JSQ3: 3rd conversion in injected sequence

### Bits 9:5  JSQ2: 2nd conversion in injected sequence

### Bits 4:0 JSQ1: 1st conversion in injected sequence 


## ADC INJECTED DATA REGISTER (ADC_JDR)
	address offset : 0x48
	reset value : 0x00000000

![Diagram](images/ADC_JDR.png)

### Bits 31:16 : Reserved 


### Bit 15:0 : read only, stored the converted data in injected mode.


### ADC REGULAR DATA REGISTER(ADC_DR)
	address offset: 0x4C
	rest value: 0x00000000

![Diagram](images/ADC_DR.png)

### Bits 31:16 : Reserved 


### Bit 15:16 : read only, stored the converted data in regular mode.



## ADC COMMON STATUS REGISTER(ADC_CSR)
	Address offset: 0x00 (this offset address is relative to ADC1 base address + 0x300)
	Reset value: 0x0000000

![Diagram](images/ADC_CSR.png)

This is a read only register, common for all the ADC.

### Bits 31:22 Reserved

### Bit 21OVR3: Overrun flag of ADC3

### Bit 20 STRT3: Regular channel Start flag of ADC3
	
### Bit 19 JSTRT3: Injected channel Start flag of ADC3
	
### Bit 18 JEOC3: Injected channel end of conversion of ADC3

### Bit 17 EOC3: End of conversion of ADC3
	
### Bit 16 AWD3: Analog watchdog flag of ADC3

### Bit 15:14 Reserved.

### Bit 7:6 reserved.

Same for the rest two group ADC2 and ADC1.

## ADC COMMON CONTROL REGISTER(ADC_CCR)
	Address offset: 0x04 (this offset address is relative to ADC1 base address + 0x300)
	Reset value: 0x0000 0000

![Diagram](images/ADC_CCR.png)

### Bits 31:24 Reserved

### Bit 23 TSVREFE: To enable Temperature sensor and VREFINT
	set and cleared by software to enable and disable the temperature sensor and the VREFINT channel.
	0: Temperature sensor and VREFINT channel disabled
	1: Temperature sensor and VREFINT channel enabled

### Bit 22 VBATE: VBAT enable
	set and cleared by software to enable and disable the VBAT channel.
	0: VBAT channel disabled
	1: VBAT channel enabled

### Bits 21:18 Reserved

### Bits 17:16 ADCPRE: ADC prescaler
	Set and cleared by software to select the frequency of the clock to the ADC. The clock is common for all the ADCs.
	00: PCLK2 divided by 2
	01: PCLK2 divided by 4
	10: PCLK2 divided by 6
	11: PCLK2 divided by 8

### Bits 15:14 : DMA: DMA for multiple ADC mode
	set and cleared by software.
	00: DMA mode disabled
	01: DMA mode 1 enabled
	10: DMA mode 2 enabled
	11: DMA mode 3 enabled

### Bit 13 DDS: DMA disable selection (for multi-ADC mode)
	This bit is set and cleared by software.
	0: No new DMA request will be accepted after last transfer(one time dma).
	1: DMA requests are accepted as long as data are converted(circular dma ).

### Bit 12: Reserved.

### Bit 11:8 DELAY: Delay between 2 sampling phases
	Set and cleared by software.

### Bit 7:5 : Reserved

### Bit 4:0 MULTI: Multi ADC mode selection
	written by software to select the operating mode.
	all the ADCs are working in independent:
	00000: Independent mode
#### 00001 to 01001: Dual mode, ADC1 and ADC2 working together, ADC3 is independent
- 00001: Combined regular simultaneous + injected simultaneous mode
- 00010: Combined regular simultaneous + alternate trigger mode
- 00011: Reserved
- 00101: Injected simultaneous mode only
- 00110: Regular simultaneous mode only
- 00111: interleaved mode only
- 01001: Alternate trigger mode only
#### 10001 to 11001: Triple mode: ADC1, 2 and 3 working together
- 10001: Combined regular simultaneous + injected simultaneous mode
- 10010: Combined regular simultaneous + alternate trigger mode
- 10011: Reserved
- 10101: Injected simultaneous mode only
- 10110: Regular simultaneous mode only
- 10111: interleaved mode only
- 11001: Alternate trigger mode only


## ADC COMMON REGULAR DATA REGISTER FOR DUAL AND TRIPLE MODE (ADC_CDR)
	
	Address offset: 0x08 (this offset address is relative to ADC1 base address + 0x300)
	reset value: 0x00000000

![Diagram](images/ADC_CDR.png)

### Bits 31:16 DATA2: 2nd data item of a pair of regular conversions
	this will contain the data of 2nd item in the pair if the ads is working in dual mode. But in triple mode it will keep 		alternating between the three adcs.

### Bits 15:0 DATA1: 1st data item of a pair of regular conversions
	this will contain the data of 1st item in the pair if the ads is working in dual mode. But in triple mode it will keep alternating between the three adcs.



	    
