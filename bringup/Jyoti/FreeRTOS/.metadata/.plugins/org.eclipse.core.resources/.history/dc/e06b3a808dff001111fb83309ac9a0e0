#include "main.h"
#include "cmsis_os.h"
#include "stdio.h"

#define GREEN GPIO_PIN_12
#define ORANGE GPIO_PIN_13
#define BLUE GPIO_PIN_14
#define RED GPIO_PIN_15

#define blueTask_STACK_SIZE 100
StaticTask_t xBlueLedControllerTaskBuffer;
StackType_t xBlueLedControllerTaskStack[blueTask_STACK_SIZE];

#define redTask_STACK_SIZE 100
StaticTask_t xRedLedControllerTaskBuffer;
StackType_t xRedLedControllerTaskStack[redTask_STACK_SIZE];

#define greenTask_STACK_SIZE 100
StaticTask_t xGreenLedControllerTaskBuffer;
StackType_t xGreenLedControllerTaskStack[greenTask_STACK_SIZE];

#define orangeTask_STACK_SIZE 100
StaticTask_t xOrangeLedControllerTaskBuffer;
StackType_t xOrangeLedControllerTaskStack[orangeTask_STACK_SIZE];

UART_HandleTypeDef huart2;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
void vBlueLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vOrangeLedControllerTask(void *pvParameters);

int __io__putchar(int ch);

int main(void)
{


  HAL_Init();


  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  xTaskCreateStatic(vBlueLedControllerTask,
		      "Blue led Controller",
			  blueTask_STACK_SIZE,
			  NULL,
			  1,
			  xBlueLedControllerTaskStack,
			  &xBlueLedControllerTaskBuffer);

  xTaskCreateStatic(vRedLedControllerTask,
                    "Red led Controller",
                    redTask_STACK_SIZE,
                    NULL,
                    1,
                    xRedLedControllerTaskStack,
                    &xRedLedControllerTaskBuffer);

  xTaskCreateStatic(vOrangeLedControllerTask,
                    "Orange led Controller",
                    orangeTask_STACK_SIZE,
                    NULL,
                    1,
                    xOrangeLedControllerTaskStack,
                    &xOrangeLedControllerTaskBuffer);

  xTaskCreateStatic(vGreenLedControllerTask,
                    "Green led Controller",
                    greenTask_STACK_SIZE,
                    NULL,
                    1,
                    xGreenLedControllerTaskStack,
                    &xGreenLedControllerTaskBuffer);

  vTaskStartScheduler();


  vTaskStartScheduler();

  while (1)
  {

  }

}

void vBlueLedControllerTask(void *pvParameters)
{
	while(1)
	{
		HAL_GPIO_TogglePin(GPIOD, BLUE);
		for(int i =0; i < 70000; i++){}
	};
}

void vRedLedControllerTask(void *pvParameters)
{
	while(1)
	{
		HAL_GPIO_TogglePin(GPIOD, RED);
		for(int i =0; i < 70000; i++){}
	};
}

void vGreenLedControllerTask(void *pvParameters)
{
	while(1)
	{
		HAL_GPIO_TogglePin(GPIOD, GREEN);
		for(int i =0; i < 70000; i++){}
	};
}

void vOrangeLedControllerTask(void *pvParameters)
{
	while(1)
	{
		HAL_GPIO_TogglePin(GPIOD, ORANGE);
		for(int i =0; i < 70000; i++){}
	};
}

void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize)
{
    static StaticTask_t xIdleTaskTCB;

    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];

    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;

    *ppxIdleTaskStackBuffer = uxIdleTaskStack;

    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
                                   StackType_t **ppxTimerTaskStackBuffer,
                                   uint32_t *pulTimerTaskStackSize)
{
    static StaticTask_t xTimerTaskTCB;

    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];

    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;

    *ppxTimerTaskStackBuffer = uxTimerTaskStack;

    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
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
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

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
