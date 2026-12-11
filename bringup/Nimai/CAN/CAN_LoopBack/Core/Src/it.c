/*
 * it.c
 *
 *  Created on: Dec 8, 2026
 *      Author: nimai
 */

#include "main.h"

void SysTick_Handler(void){
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
}
