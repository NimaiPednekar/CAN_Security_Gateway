/*
 * exti.c
 *
 *  Created on: Dec 21, 2026
 *      Author: desd
 */

#include "stm32f1xx.h"

void pc13_interrupt_init(void)
{
    __disable_irq();

    RCC->APB2ENR |= (1U << 4) | (1U << 0);

    GPIOC->CRH &= ~(0xFU << 20);
    GPIOC->CRH |=  (0x8U << 20);
    GPIOC->ODR |=  (1U << 13);

    AFIO->EXTICR[3] &= ~(0xFU << 4);
    AFIO->EXTICR[3] |=  (0x2U << 4);

    EXTI->IMR  |= (1U << 13);
    EXTI->FTSR |= (1U << 13);

    NVIC_SetPriority(EXTI15_10_IRQn, 6);
    NVIC_EnableIRQ(EXTI15_10_IRQn);

    __enable_irq();
}

void gpio_init(void)
{
    RCC->APB2ENR |= (1U << 4);

    GPIOC->CRH &= ~(0xFU << 20);
    GPIOC->CRH |=  (0x8U << 20);
    GPIOC->ODR |=  (1U << 13);
}

uint8_t read_digital_sensor(void)
{
    if (GPIOC->IDR & (1U << 13))
    {
        return 1;
    }
    return 0;
}

