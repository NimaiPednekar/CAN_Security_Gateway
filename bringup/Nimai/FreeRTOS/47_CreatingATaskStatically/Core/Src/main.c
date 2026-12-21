#include "main.h"
#include "cmsis_os.h"

UART_HandleTypeDef huart2;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

#define STACK_SIZE 256

StaticTask_t xBlueLedControllerTaskBuffer;
StackType_t xBlueLedControllerStack[STACK_SIZE];

StaticTask_t xRedLedControllerTaskBuffer;
StackType_t xRedLedControllerStack[STACK_SIZE];

StaticTask_t xGreenLedControllerTaskBuffer;
StackType_t xGreenLedControllerStack[STACK_SIZE];

StaticTask_t xOrangeLedControllerTaskBuffer;
StackType_t xOrangeLedControllerStack[STACK_SIZE];

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);
void vOrangeLedControllerTask(void *pvParameters);

int main(void)
{

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();

  xTaskCreateStatic(vBlueLedControllerTask,
		  	  	  	"BlueLedController",
					STACK_SIZE,
					NULL,
					1,
					xBlueLedControllerStack,
					&xBlueLedControllerTaskBuffer
					);

  xTaskCreateStatic(vRedLedControllerTask,
  		  	  	  	"RedLedController",
  					STACK_SIZE,
  					NULL,
  					1,
  					xRedLedControllerStack,
  					&xRedLedControllerTaskBuffer
  					);

  xTaskCreateStatic(vOrangeLedControllerTask,
  		  	  	  	"OrangeLedController",
  					STACK_SIZE,
  					NULL,
  					1,
  					xOrangeLedControllerStack,
  					&xOrangeLedControllerTaskBuffer
  					);

  xTaskCreateStatic(vGreenLedControllerTask,
  		  	  	  	"GreenLedController",
  					STACK_SIZE,
  					NULL,
  					1,
  					xGreenLedControllerStack,
  					&xGreenLedControllerTaskBuffer
  					);

  vTaskStartScheduler();

  while (1)
  {

  }
}

void vBlueLedControllerTask(void *pvParameters){

	while(1){
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_15);
		for(int i = 0; i < 700000; i++){}
	}
}

void vRedLedControllerTask(void *pvParameters){

	while(1){
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
		for(int i = 0; i < 700000; i++){}
	}
}

void vGreenLedControllerTask(void *pvParameters){

	while(1){
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
		for(int i = 0; i < 700000; i++){}
	}
}

void vOrangeLedControllerTask(void *pvParameters){

	while(1){
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
		for(int i = 0; i < 700000; i++){}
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

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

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
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
