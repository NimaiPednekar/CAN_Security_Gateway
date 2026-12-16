/*
 * msp.c
 *  Created on: Dec 14, 2026
 */

/*
 * MSP (MCU Support Package): low-level hardware setup (clocks, pins, NVIC).
 * The HAL init functions call these automatically:
 *   HAL_Init()      -> HAL_MspInit()
 *   HAL_UART_Init() -> HAL_UART_MspInit()
 *   HAL_CAN_Init()  -> HAL_CAN_MspInit()
 */

#include "main.h"

/**
  * @brief  Core-level setup: interrupt priority grouping and fault exceptions
  */
void HAL_MspInit(void)
{
	/* All 4 priority bits for preemption priority, none for sub-priority */
	HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	/* Set SHCSR bits 16, 17, 18: enable MemManage, BusFault and UsageFault */
	SCB->SHCSR |= 0x7 << 16;

	/* Give the fault exceptions the highest configurable priority */
	HAL_NVIC_SetPriority(MemoryManagement_IRQn,0,0);
	HAL_NVIC_SetPriority(BusFault_IRQn,0,0);
	HAL_NVIC_SetPriority(UsageFault_IRQn,0,0);

}

/**
  * @brief  USART2 hardware setup: PA2 = TX, PA3 = RX
  * @param  huart: UART handle (not checked, so this assumes USART2)
  */
 void HAL_UART_MspInit(UART_HandleTypeDef *huart)
 {
	 GPIO_InitTypeDef gpio_uart;

	 /* Enable the clocks for USART2 and GPIOA */
	 __HAL_RCC_USART2_CLK_ENABLE();
	 __HAL_RCC_GPIOA_CLK_ENABLE();

	 /* PA2 as USART2_TX (alternate function 7) */
	 gpio_uart.Pin = GPIO_PIN_2;
	 gpio_uart.Mode = GPIO_MODE_AF_PP;
	 gpio_uart.Pull = GPIO_PULLUP;              /* keeps the idle line high */
	 gpio_uart.Speed = GPIO_SPEED_FREQ_LOW;     /* enough for 115200 baud */
	 gpio_uart.Alternate= GPIO_AF7_USART2;
	 HAL_GPIO_Init(GPIOA,&gpio_uart);

	 /* PA3 as USART2_RX, same settings */
	 gpio_uart.Pin = GPIO_PIN_3;
	 HAL_GPIO_Init(GPIOA,&gpio_uart);

	 /* Enable the USART2 interrupt at the lowest priority (15).
	    The current program transmits by polling and does not use it. */
	 HAL_NVIC_EnableIRQ(USART2_IRQn);
	 HAL_NVIC_SetPriority(USART2_IRQn,15,0);
 }

/**
  * @brief  CAN1 hardware setup: PA11 = RX, PA12 = TX
  * @param  hcan: CAN handle (not checked, so this assumes CAN1)
  * @note   GPIOA's clock is not enabled here. It works because
  *         HAL_UART_MspInit() runs first and enables it.
  *         A real bus also needs an external CAN transceiver.
  */
 void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
 {
   GPIO_InitTypeDef GPIO_InitStruct;

   __HAL_RCC_CAN1_CLK_ENABLE();   /* enable the CAN1 peripheral clock */

 	/* PA11 and PA12 as CAN1 pins (alternate function 9) */
 	GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12;
 	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
 	GPIO_InitStruct.Pull = GPIO_NOPULL;
 	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
 	GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
 	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
 }