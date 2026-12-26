
#include "main.h"
#include "cmsis_os.h"



#include <stdio.h>



#define STACK_SIZE (256 * 4)



UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
typedef uint32_t TaskProfiler;
volatile TaskProfiler OrangeTaskProfiler, WhiteTaskProfiler,BlackTaskProfiler, RedTaskProfiler;
/* USER CODE END PV */

/* Private function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
void orangeTask(void *pvParams);
void whiteTask(void *pvParams);
void blackTask(void *pvParams);
void redTask(void *pvParams);
void monitorTask(void *pvParams);
/* USER CODE END PFP */

/* Private user code s*/
/* USER CODE BEGIN 0 */
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

static void busyWait(void)
{
    for (volatile int i = 0; i < 100000; i++) { }
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  printf("Boot OK\r\n");
  /* USER CODE END 2 */

  /* Initialize the kernel */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_THREADS */
  const osThreadAttr_t orange_attr  = { .name = "Orange",.priority = osPriorityNormal,.stack_size = STACK_SIZE };
  const osThreadAttr_t white_attr   = { .name = "White", .priority = osPriorityNormal, .stack_size = STACK_SIZE };
  const osThreadAttr_t black_attr   = { .name = "Black", .priority = osPriorityNormal, .stack_size = STACK_SIZE };
  const osThreadAttr_t red_attr     = { .name = "Red", .priority = osPriorityNormal,.stack_size = STACK_SIZE };
  const osThreadAttr_t monitor_attr = { .name = "Monitor",.priority = osPriorityAboveNormal,.stack_size = STACK_SIZE };

  osThreadNew(orangeTask, NULL, &orange_attr);
  osThreadNew(whiteTask, NULL, &white_attr);
  osThreadNew(blackTask, NULL, &black_attr);
  osThreadNew(redTask,NULL, &red_attr);
  osThreadNew(monitorTask,NULL, &monitor_attr);
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  osKernelStart();

  /* USER CODE BEGIN WHILE */
  while (1)
  {
  }
  /* USER CODE END WHILE */
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef osc = {0};
  RCC_ClkInitTypeDef clk = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  osc.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  osc.HSIState = RCC_HSI_ON;
  osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  osc.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&osc) != HAL_OK) Error_Handler();

  clk.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  clk.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
  clk.APB1CLKDivider = RCC_HCLK_DIV1;
  clk.APB2CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_0) != HAL_OK) Error_Handler();
}

static void MX_USART2_UART_Init(void)
{
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK) Error_Handler();
}

static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  GPIO_InitTypeDef gpio = {0};
  gpio.Pin = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
  gpio.Mode = GPIO_MODE_OUTPUT_PP;
  gpio.Pull = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &gpio);
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void orangeTask(void *pvParams)
{
  while (1)
  {
    OrangeTaskProfiler++;
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    busyWait();
  }
}

void whiteTask(void *pvParams)
{
  while (1)
  {
    WhiteTaskProfiler++;
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
    busyWait();
  }
}

void blackTask(void *pvParams)
{
  while (1)
  {
    BlackTaskProfiler++;
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_15);
    busyWait();
  }
}

void redTask(void *pvParams)
{
  while (1)
  {
    RedTaskProfiler++;
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_14);
    busyWait();
  }
}

void monitorTask(void *pvParams)
{
  while (1)
  {
    printf("O=%lu W=%lu B=%lu R=%lu\r\n",OrangeTaskProfiler, WhiteTaskProfiler,BlackTaskProfiler, RedTaskProfiler);
    osDelay(1000);
  }
}
/* USER CODE END 4 */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM1) HAL_IncTick();
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
