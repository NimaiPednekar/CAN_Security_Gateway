/*
 * uart.h
 *
 *  Created on: Dec 21, 2026
 *      Author: Prathamesh
 */

#ifndef __UART_H_
#define __UART_H_

#include "stm32f4xx_hal.h"

extern UART_HandleTypeDef huart2;

void MX_USART2_UART_RX_Init(void);
void MX_USART2_UART_TX_Init(void);
char USART2_read(void);

#endif /* INC_UART_H_ */
