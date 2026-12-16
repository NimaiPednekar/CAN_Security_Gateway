/*
 *  Created on: Dec 14, 2026
 */

#include "main.h"
void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}


