#ifndef INC_OLED_H_
#define INC_OLED_H_

#include "main.h"
#include <stdint.h>

#define OLED_WIDTH      128U
#define OLED_PAGES      8U
#define OLED_ADDR_1     (0x3CU << 1)
#define OLED_ADDR_2     (0x3DU << 1)

HAL_StatusTypeDef OLED_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef OLED_Clear(void);
HAL_StatusTypeDef OLED_PrintLine(uint8_t line, const char *text);

#endif /* INC_OLED_H_ */
