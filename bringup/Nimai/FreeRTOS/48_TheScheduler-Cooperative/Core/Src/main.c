#include "main.h"
#include "cmsis_os.h"
#include <stdio.h>
#include "uart.h"
#include "exti.h"
#include "adc.h"

#define STACK_SIZE 128

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
int __io_putchar(int ch);

typedef uint32_t TaskProfiler_t;

TaskProfiler_t Orange_TaskProfiler, Red_TaskProfiler, Green_TaskProfiler, Blue_TaskProfiler;

void vBlueLedControllerTask(void *pvParameters);
void vRedLedControllerTask(void *pvParameters);
void vGreenLedControllerTask(void *pvParameters);
void vOrangeLedControllerTask(void *pvParameters);

const TickType_t _50ms = pdMS_TO_TICKS(50);

int main(void)
{
  HAL_Init();

  SystemClock_Config();

  MX_GPIO_Init();
  USART2_UART_TX_Init();

  xTaskCreate(vOrangeLedControllerTask, "Orange Led Controller", 256, NULL, 1, NULL);
  xTaskCreate(vRedLedControllerTask, "Red Led Controller", 256, NULL, 2, NULL);
  xTaskCreate(vGreenLedControllerTask, "Green Led Controller", 256, NULL, 2, NULL);
  xTaskCreate(vBlueLedControllerTask, "Blue Led Controller", 256, NULL, 1, NULL);

  vTaskStartScheduler();

  while (1)
  {

  }
}

void vBlueLedControllerTask(void *pvParameters){

	while(1){
		Blue_TaskProfiler++;
		for(int i = 0; i < 700000; i++){}
		//vTaskDelay(_50ms);
		taskYIELD();
	}
}

void vRedLedControllerTask(void *pvParameters){

	while(1){
		Red_TaskProfiler++;
		for(int i = 0; i < 700000; i++){}
		//vTaskDelay(_50ms);
		taskYIELD();
	}
}

void vOrangeLedControllerTask(void *pvParameters){

	while(1){
		Orange_TaskProfiler++;
		for(int i = 0; i < 700000; i++){}
		//vTaskDelay(_50ms);
		taskYIELD();
	}
}

void vGreenLedControllerTask(void *pvParameters){

	while(1){
		Green_TaskProfiler++;
		for(int i = 0; i < 700000; i++){}
		//vTaskDelay(_50ms);
		taskYIELD();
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
