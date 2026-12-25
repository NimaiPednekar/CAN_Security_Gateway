/*
 * adc.c
 *
 *  Created on: Dec 21, 2026
 *      Author: Prathamesh
 */

#include "stm32f407xx.h"

void adc_init(void)
{
	RCC->AHB1ENR |= (1U<<0); //Enable clock for GPIOA
	RCC->APB1ENR |= (1U<<0); //Enable clock for ADC1

	GPIOA->MODER |= 0xC; // Set PA1 as analog

	ADC1->CR2 = 0;	//SW trigger
	ADC1->SQR3 = 1;	//conversion sequence starts at ch 1
	ADC1->SQR1 = 0;	//conversion sequence length 1
	ADC1->CR2 |= 1;	//enable ADC1
}

uint32_t read_analog_sensor(void)
{
	ADC1->CR2 |= (1U<<30);	//start conversion

	while(!(ADC1->SR & 2)){} //wait for conversion to complete

	return ADC1->DR; //Return results

}
