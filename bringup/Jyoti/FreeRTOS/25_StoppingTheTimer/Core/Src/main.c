#include "main.h"
#include "cmsis_os.h"
#include "stdio.h"
#include "uart.h"
#include "adc.h"
#include "exti.h"
#include "semphr.h"


void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void USART2_UART_TX_Init(void);
void USART2_UART_RX_Init(void);

int __io__putchar(int ch);
void prvAutoRelaodTimerCallback(TimerHandle_t xTimer);
void prvOneShotTimerCallback(TimerHandle_t xTimer);

//the periods assigned to the one-shot and auto-reload timers respectively.
#define mainONE_SHOT_TIMER_PERIOD		(pdMS_TO_TICKS(4000UL))
#define mainAUTO_RELOAD_TIMER_PERIOD	(pdMS_TO_TICKS(500UL))

TimerHandle_t xAutoReloadTimer, xOneShotTimer;
BaseType_t xTimer1Started, xTimer2Started;

int main(void)
{


  HAL_Init();


  SystemClock_Config();
  MX_GPIO_Init();
  USART2_UART_TX_Init();
  gpio_init();
  adc_init();

  printf("System initializing..\r\n");

  xOneShotTimer = xTimerCreate("OneShot",
		                        mainONE_SHOT_TIMER_PERIOD,
								pdFALSE,
								0,
								prvOneShotTimerCallback);

  xAutoReloadTimer = xTimerCreate("Auto-Relaod",
		                          mainAUTO_RELOAD_TIMER_PERIOD,
  								  pdTRUE,
  								  0,
  								  prvAutoRelaodTimerCallback);

  xTimer1Started = xTimerStart(xOneShotTimer, 0);
  xTimer2Started = xTimerStart(xAutoReloadTimer, 0);

  vTaskStartScheduler();


  while (1)
  {

  }

}

void prvOneShotTimerCallback(TimerHandle_t xTimer)
{
	static TickType_t xTimeNow;
	//obtain the current tick count.
	xTimeNow = xTaskGetTickCount();
	printf("One-shot timer callback executing : %d\r\n",(int)xTimeNow);
}

uint32_t timeout_count = 0;
const uint8_t STOP_MART = 10;
void prvAutoRelaodTimerCallback(TimerHandle_t xTimer)
{
	static TickType_t xTimeNow;
		//obtain the current tick count.
		xTimeNow = xTaskGetTickCount();
		printf("Auto-Reload timer callback executing : %d\r\n",(int)xTimeNow);
		timeout_count++;
		if(timeout_count == STOP_MART)
		{
			printf("STOP MARK reached : %d \n\r",(int)xTimeNow);
			xTimerStop(xAutoReloadTimer, 0);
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
