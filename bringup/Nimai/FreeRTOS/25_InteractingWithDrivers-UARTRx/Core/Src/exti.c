/*
 * exti.c
 *
 *  Created on: Dec 20, 2026
 *      Author: nimai
 */

#include "stm32f4xx_hal.h"

void p0_interrupt_init(void){

	// Enable GPIOA clock
	RCC->AHB1ENR |= (1 << 0);

	// Enable SYSCFG Clock
	RCC->APB2ENR |= (1 << 14);

	// Configure PA0 for push button interrupt
	GPIOA->MODER &= ~(1 << 0 | 1 << 1);

	// Clear port selection for EXTI0
	SYSCFG->EXTICR[0] &= ~(0xFU << 0);

	// unmask EXTI0
	EXTI->IMR  |= (1U << 0);

	// select falling edge trigger
	EXTI->RTSR |= (1U << 0);

	NVIC_SetPriority(EXTI0_IRQn, 6);

	NVIC_EnableIRQ(EXTI0_IRQn);

}

void gpio_init(void){

	// Enable GPIOA clock
	RCC->AHB1ENR |= (1 << 0);
}

uint8_t read_digital_sensor(void){

	if(GPIOA->IDR & 0x0001){
		return 1;
	} else {
		return 0;
	}
}
