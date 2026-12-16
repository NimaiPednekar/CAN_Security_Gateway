
# ADC 

An adc converts the analog signal to digital values . Analog valuse can be voltage of a signal. The resolutiomn depentson the no. of bits 

digital value = (Vin/Vref)*((2^n) - 1)

## ADC modes in STM32

### Single conversion mode 
Here ADC will perform one conversion and then it will stop. It can be triggered by either software or harware interrupt depending on the requirement.

USE: for occasional reading like checking batter voltage, etc.

### Continous conversion mode 
The continous conversion will happen continously. It will start the next conversion as soon as the previous conversion ends.

Use: constant monitoring of a signal.

### Normal (regular) mode
These are the routine conversions,It runs in a sequence which is programmed . 16 channels can be configured in various order to decide the sequence. All results share one data register as only one data register is available, so DMA is normally used with multiple channels to avoid overwriting data.

Use: everyday sensor sampling.

### Injected Mode
These are high-priority conversions. it can be configured for upto 4 channels. An injected trigger interrupts the regular conversion, converts the injected channels, and then the regular sequence resumes. Each injected channel has its own data register.

Use: urgent readings, such as motor current at a precise instant.

### Discontinous mode 
The channel sequence is split into small groups, and each trigger converts only the next group . the no. of channel in each group can be up to 8 channels for regular conversions.

Example: for channels 0, 1, 2, 3, 4, 5 with a group size of 2:

- Trigger 1 -> 0, 1
- Trigger 2 -> 2, 3
- Trigger 3 -> 4, 5

Use: sampling different channels at different trigger events.




