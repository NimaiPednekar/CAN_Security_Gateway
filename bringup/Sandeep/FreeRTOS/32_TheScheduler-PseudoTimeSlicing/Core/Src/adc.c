#include "stm32f1xx.h"

void adc_init(void)
{

    RCC->APB2ENR |= (1U << 2) | (1U << 9);


    GPIOA->CRL &= ~(0xFU << 0);


    ADC1->CR2 = 0;
    ADC1->SQR1 = 0;
    ADC1->SQR3 = 0;

    ADC1->CR2 |= (7U << 17) | (1U << 20);


    ADC1->CR2 |= (1U << 0);
    for (volatile int i = 0; i < 1000; i++);

    ADC1->CR2 |= (1U << 3);
    while (ADC1->CR2 & (1U << 3));
    ADC1->CR2 |= (1U << 2);
    while (ADC1->CR2 & (1U << 2));
}

uint32_t read_analog_sensor(void)
{
    ADC1->CR2 |= (1U << 22);
    while (!(ADC1->SR & (1U << 1)));
    return ADC1->DR;
}
