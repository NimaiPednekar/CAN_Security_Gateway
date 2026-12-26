
#include "main.h"
#include "cmsis_os.h"


/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* Private define*/
/* USER CODE BEGIN PD */
#define STACK_SIZE (256 * 4) 
/* USER CODE END PD */

/* Private variables */
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
typedef uint32_t TaskProfiler;
volatile TaskProfiler OrangeTaskProfiler, WhiteTaskProfiler, BlackTaskProfiler, RedTaskProfiler;
volatile TaskProfiler timer1_profiler, timer2_profiler;

osThreadId_t orange_id, white_id, black_id, red_id;
osTimerId_t timer1_id, timer2_id;
osMutexId_t mutex_1 = NULL;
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
void timer1_callback_function(void *args);
void timer2_callback_function(void *args);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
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

  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  const osMutexAttr_t mutex_attributes = { .name = "printMutex" };
  mutex_1 = osMutexNew(&mutex_attributes);
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_TIMERS */
  timer1_id = osTimerNew(timer1_callback_function, osTimerOnce, NULL, NULL);
  timer2_id = osTimerNew(timer2_callback_function, osTimerPeriodic, NULL, NULL);
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_THREADS */
  const osThreadAttr_t orange_attr = { .name = "Orange", .priority = osPriorityNormal,  .stack_size = STACK_SIZE };
  const osThreadAttr_t white_attr  = { .name = "White",  .priority = osPriorityNormal1, .stack_size = STACK_SIZE };
  const osThreadAttr_t black_attr  = { .name = "Black",  .priority = osPriorityNormal2, .stack_size = STACK_SIZE };
  const osThreadAttr_t red_attr    = { .name = "Red",    .priority = osPriorityNormal3, .stack_size = STACK_SIZE };

  orange_id = osThreadNew(orangeTask, NULL, &orange_attr);
  white_id  = osThreadNew(whiteTask,  NULL, &white_attr);
  black_id  = osThreadNew(blackTask,  NULL, &black_attr);
  red_id    = osThreadNew(redTask,    NULL, &red_attr);
  /* USER CODE END RTOS_THREADS */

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
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
static void safePrint(const char *text)
{
  osMutexAcquire(mutex_1, osWaitForever);
  printf("%s", text);
  osMutexRelease(mutex_1);
}

void orangeTask(void *pvParams)
{
  while (1)
  {
    OrangeTaskProfiler++;
    safePrint("I am printing this from the Orange Thread.\r\n");
    osDelay(100);
  }
}

void whiteTask(void *pvParams)
{
  while (1)
  {
    WhiteTaskProfiler++;
    safePrint("I am printing this from the White Thread.\r\n");
    osDelay(100);
  }
}

void blackTask(void *pvParams)
{
  osTimerStart(timer1_id, 500);
  osTimerStart(timer2_id, 100);

  while (1)
  {
    BlackTaskProfiler++;
    safePrint("I am printing this from the Black Thread.\r\n");
    osDelay(100);
  }
}

void redTask(void *pvParams)
{
  while (1)
  {
    RedTaskProfiler++;
    safePrint("I am printing this from the Red Thread.\r\n");
    osDelay(100);
  }
}

void timer1_callback_function(void *args) { timer1_profiler++; }
void timer2_callback_function(void *args) { timer2_profiler++; }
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
