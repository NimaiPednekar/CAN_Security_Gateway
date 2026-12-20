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

SemaphoreHandle_t xSerialSemaphore;

void digital_sensor_task(void *pvParameters);
void analog_sensor_task(void *pvParameters);

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  USART2_UART_TX_Init();
  adc_init();

  printf("System Initializing\r\n");

  xSerialSemaphore = xSemaphoreCreateCounting(1, 1);

  xTaskCreate(digital_sensor_task, "ButtonRead", 128, NULL, 1, NULL);
  xTaskCreate(analog_sensor_task, "SensorRead", 128, NULL, 1, NULL);

  vTaskStartScheduler();

  while (1)
  {

  }
}

void digital_sensor_task(void *pvParameters){

	gpio_init();

	while(1){
		btn_state = read_digital_sensor();

		// See if we can obtain or "take" the serial semaphore.
		// If the semaphore is not available, wait 5 ticks of the scheduler to see if it becomes free.
		if(xSemaphoreTake(xSerialSemaphore, (TickType_t)5) == pdTRUE){
			printf("The button state is : %d\r\n", btn_state);
			xSemaphoreGive(xSerialSemaphore); // Free the semaphore
		}
		vTaskDelay(1);
	}
}

void analog_sensor_task(void *pvParameters){

	adc_init();

	while(1){
		sensor_value = read_analog_sensor();

		if(xSemaphoreTake(xSerialSemaphore, (TickType_t)5) == pdTRUE){
			printf("The sensor value is : %ld\r\n", sensor_value);
			xSemaphoreGive(xSerialSemaphore); // Free the semaphore
		}
		vTaskDelay(1);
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
