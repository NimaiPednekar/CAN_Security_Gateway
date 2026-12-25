#include "main.h"
#include "cmsis_os.h"
#include "stdio.h"
#include "uart.h"
#include "adc.h"
#include "exti.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"

#define TASK1_BIT (1UL << 0UL)
#define TASK2_BIT (1UL << 1UL)
#define TASK3_BIT (1UL << 2UL)

void SystemClock_Config(void);
static void MX_GPIO_Init(void);

static void OutputTask(void *pvParameters);
static void InputTask1(void *pvParameters);
static void InputTask2(void *pvParameters);
static void InputTask3(void *pvParameters);

EventGroupHandle_t xEventGroup;

static TickType_t xDelay500ms = pdMS_TO_TICKS(500UL);

int main(void)
{


  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  USART2_UART_TX_Init();

  printf("System Initializing..\n\r");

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

static void InputTask1(void *pvParameters)
{
	while(1)
	{
		xEventGroupSetBits(xEventGroup, TASK1_BIT);
	}
}

static void InputTask2(void *pvParameters)
{
	while(1)
	{
		xEventGroupSetBits(xEventGroup, TASK2_BIT);
	}
}

static void InputTask3(void *pvParameters)
{
	while(1)
	{
		xEventGroupSetBits(xEventGroup, TASK3_BIT);
	}
}

static void OutputTask(void *pvParameters)
{
		const EventBits_t xBitsToWaitFor = (TASK1_BIT | TASK2_BIT | TASK3_BIT);

		EventBits_t xEventGroupValue;

		while(1)
		{
			xEventGroupValue = xEventGroupWaitBits(//the event group to read.
					xEventGroup,
					xBitsToWaitFor,
					pdTRUE,
					pdFALSE,
					portMAX_DELAY);

			if((xEventGroupValue & TASK1_BIT) != 0)
			{
				printf("Bit Reading task: event bit 0 set - task 1\r\n");
			}
			if((xEventGroupValue & TASK2_BIT) != 0)
			{
				printf("Bit Reading task: event bit 0 set - task 2\r\n");
			}
			if((xEventGroupValue & TASK3_BIT) != 0)
			{
				printf("Bit Reading task: event bit 0 set - task 3\r\n");
			}
			vTaskDelay(xDelay500ms);
		}
}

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

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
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

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
