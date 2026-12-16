/*
 * msp.c
 *  Created on: Dec 14, 2026
 */

#include "main.h"
void HAL_MspInit(void)
{
	HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);// Use 4 preemption priority bits and 0 subpriority bits

	SCB->SHCSR |= 0x7 << 16;// Enable MemManage (bit 16), BusFault (bit 17), and UsageFault (bit 18)

	HAL_NVIC_SetPriority(MemoryManagement_IRQn,0,0);// Set highest preemption priority (0)
	HAL_NVIC_SetPriority(BusFault_IRQn,0,0);// Set highest preemption priority (0)
	HAL_NVIC_SetPriority(UsageFault_IRQn,0,0);// Set highest preemption priority (0)

}
 void HAL_UART_MspInit(UART_HandleTypeDef *huart)
 {
	 GPIO_InitTypeDef gpio_uart;
	 __HAL_RCC_USART2_CLK_ENABLE();
	 __HAL_RCC_GPIOA_CLK_ENABLE();

	 gpio_uart.Pin = GPIO_PIN_2;// Select PA2 (USART2_TX)
	 gpio_uart.Mode = GPIO_MODE_AF_PP;// Configure pin as alternate-function push-pull
	 gpio_uart.Pull = GPIO_PULLUP;// Enable internal pull-up resistor on PA2
	 gpio_uart.Speed = GPIO_SPEED_FREQ_LOW;
	 gpio_uart.Alternate= GPIO_AF7_USART2;// Map PA2 to alternate function AF7 (USART2)
	 HAL_GPIO_Init(GPIOA,&gpio_uart);// Apply configuration to PA2

	 gpio_uart.Pin = GPIO_PIN_3;// Select PA3 (USART2_RX
	 HAL_GPIO_Init(GPIOA,&gpio_uart);// Apply configuration to PA3

	 HAL_NVIC_EnableIRQ(USART2_IRQn);// Enable USART2 global interrupt in NVIC
	 HAL_NVIC_SetPriority(USART2_IRQn,15,0);// Set USART2 interrupt priority to lowest preemption level (15
 }
 // Enable peripheral clock for CAN1 controller
 void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
 {
   GPIO_InitTypeDef GPIO_InitStruct;

   __HAL_RCC_CAN1_CLK_ENABLE();

 	GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12;// Select PA11 (CAN1_RX) and PA12 (CAN1_TX)
 	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;// Configure pins as alternate-function push-pull
 	GPIO_InitStruct.Pull = GPIO_NOPULL;
 	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
 	GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;// Map PA11 and PA12 to alternate function AF9 (CAN1)
 	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);// Apply configuration to PA11 and PA12
 }

