#include "main.h"
#include "cmsis_os.h"
#include <stdio.h>
#include "uart.h"
#include "exti.h"
#include "adc.h"

#define TASK1_BIT (1UL << 0UL)
#define TASK2_BIT (1UL << 1UL)
#define TASK3_BIT (1UL << 2UL)

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
int __io_putchar(int ch);

EventGroupHandle_t xEventGroup;

const TickType_t xDelay500ms = pdMS_TO_TICKS(500UL);

static void InputTask1(void *pvParameters);
static void InputTask2(void *pvParameters);
static void InputTask3(void *pvParameters);
static void OutputTask(void *pvParameters);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  USART2_UART_TX_Init();

  printf("System Initializing...\r\n");

  xEventGroup = xEventGroupCreate();

  xTaskCreate(InputTask1, "InputTask 1", 100, NULL, 1, NULL);
  xTaskCreate(InputTask2, "InputTask 2", 100, NULL, 1, NULL);
  xTaskCreate(InputTask3, "InputTask 3", 100, NULL, 1, NULL);

  xTaskCreate(OutputTask, "OutputTask", 100, NULL, 1, NULL);

  vTaskStartScheduler();

  while (1)
  {

  }
}

static void InputTask1(void *pvParameters){

	while(1){
		// Do something...
		xEventGroupSetBits(xEventGroup, TASK1_BIT);
	}
}

static void InputTask2(void *pvParameters){

	while(1){
		// Do something...
		//xEventGroupSetBits(xEventGroup, TASK2_BIT);
	}
}

static void InputTask3(void *pvParameters){

	while(1){
		// Do something...
		xEventGroupSetBits(xEventGroup, TASK3_BIT);
	}
}

static void OutputTask(void *pvParameters){

	const EventBits_t xBitsToWaitFor = (TASK1_BIT | TASK2_BIT | TASK3_BIT);

	EventBits_t xEventGroupValue;

	while(1){

		xEventGroupValue = xEventGroupWaitBits(xEventGroup, xBitsToWaitFor, pdTRUE, pdFALSE, portMAX_DELAY);

		if((xEventGroupValue & TASK1_BIT) != 0){
			printf("Bit reading task -\t event bit 0 was set - TASK 1\r\n");
		}

		if((xEventGroupValue & TASK2_BIT) != 0){
			printf("Bit reading task -\t event bit 1 was set - TASK 2\r\n");
		}

		if((xEventGroupValue & TASK3_BIT) != 0){
			printf("Bit reading task -\t event bit 2 was set - TASK 3\r\n");
		}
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
