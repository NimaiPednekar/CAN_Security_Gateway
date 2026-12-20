#include "main.h"
#include "cmsis_os.h"
#include <stdio.h>
#include "uart.h"
#include "exti.h"
#include "adc.h"

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
int __io_putchar(int ch);

uint8_t btn_state;
uint32_t sensor_value;

void digital_sensor_task(void *pvParameters);
void analog_sensor_task(void *pvParameters);
void lcd_task(void *pvParameters);

QueueHandle_t xPrintQueue;

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  USART2_UART_TX_Init();
  adc_init();

  printf("System Initializing\r\n");

  xTaskCreate(digital_sensor_task, "ButtonRead", 128, NULL, 1, NULL);
  xTaskCreate(analog_sensor_task, "SensorRead", 128, NULL, 1, NULL);
  xTaskCreate(lcd_task, "GateKeeper", 128, NULL, 0, NULL);

  xPrintQueue = xQueueCreate(2, sizeof(int32_t));

  vTaskStartScheduler();

  while (1)
  {

  }
}

void digital_sensor_task(void *pvParameters){

	gpio_init();

	while(1){
		btn_state = read_digital_sensor();
		xQueueSendToBack(xPrintQueue, &btn_state, 0);
		vTaskDelay(10);
	}
}

void analog_sensor_task(void *pvParameters){

	adc_init();

	while(1){
		sensor_value = read_analog_sensor();
		xQueueSendToBack(xPrintQueue, &sensor_value, 0);
		vTaskDelay(10);
	}
}

int value_to_print;

void lcd_task(void *pvParameters){

	while(1){
		// wait for a message to arrive
		xQueueReceive(xPrintQueue, &value_to_print, portMAX_DELAY);
		printf("New Value: %d\n\r", value_to_print);
	}
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}


void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
