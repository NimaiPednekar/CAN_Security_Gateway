/*
 * exti.h
 *
 *  Created on: Dec 21, 2026
 *      Author: desd
 */

#ifndef INC_EXTI_H_
#define INC_EXTI_H_

void pc13_interrupt_init(void);
void gpio_init(void);
uint8_t read_digital_sensor(void);

#endif /* INC_EXTI_H_ */
