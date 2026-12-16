// created on 14-12-2026

/*
 * CAN1 loopback demo (STM32F4, HAL)
 *
 * 1. Runs the system clock from HSE through the PLL (50 MHz).
 * 2. Sets up PD12, USART2 (115200 8N1) and CAN1 in loopback mode.
 * 3. Sends "HELLO" on CAN1, receives it back through RX FIFO0 and
 *    reports the result on USART2.
 *
 * Loopback mode lets CAN1 receive its own frames, so no second node is needed.
 */

#include "stm32f4xx_hal.h"
#include "main.h"      /* SYS_CLOCK_FREQ_xx_MHZ macros */
#include <stdio.h>     /* sprintf */
#include <string.h>    /* strlen */

/* Function prototypes */
void SystemClock_Config_HSE(uint8_t clock_freq);
void Error_handler(void);
void USART2_Init(void);
void CAN1_Init(void);
void GPIO_Init(void);
void CAN1_TX(void);
void CAN1_RX(void);
void CAN_Filter_Config(void);

/* Peripheral handles: hold each peripheral's configuration and state */
UART_HandleTypeDef husart2;
CAN_HandleTypeDef hcan1;

int main(){

	/* Reset peripherals, initialise Flash interface and SysTick */
	HAL_Init();
	SystemClock_Config_HSE(SYS_CLOCK_FREQ_50_MHZ);
	GPIO_Init();
	USART2_Init();

	/* Configure CAN and its filter while it is still in initialisation mode */
	CAN1_Init();
	CAN_Filter_Config();

	/* Leave initialisation mode so CAN1 can send and receive */
	if(HAL_CAN_Start(&hcan1) != HAL_OK)
		Error_handler();

	CAN1_TX();

	CAN1_RX();

	/* Nothing more to do */
	while(1);
	return 0;
}

/**
  * @brief  Configure system clock from HSE through the PLL
  * @param  clock_freq: target SYSCLK (50, 84 or 120 MHz macro)
  * @retval None
  * @note   SYSCLK = (HSE / PLLM) * PLLN / PLLP
  *         The values below assume an 8 MHz HSE crystal.
  */
void SystemClock_Config_HSE(uint8_t clock_freq)
{
  RCC_OscInitTypeDef Osc_Init;    /* oscillator and PLL settings */
  RCC_ClkInitTypeDef Clock_Init;  /* bus clock settings */
  uint8_t flash_latency=0;        /* Flash wait states */

  /* Turn on HSE and use it as the PLL input */
  Osc_Init.OscillatorType = RCC_OSCILLATORTYPE_HSE ;
  Osc_Init.HSEState = RCC_HSE_ON;
  Osc_Init.PLL.PLLState = RCC_PLL_ON;
  Osc_Init.PLL.PLLSource = RCC_PLLSOURCE_HSE;

  switch(clock_freq) {
  case SYS_CLOCK_FREQ_50_MHZ:
    /* SYSCLK 50 MHz, APB1 25 MHz, APB2 50 MHz */
    Osc_Init.PLL.PLLM = 4;              /* VCO input  = 8 / 4   = 2 MHz   */
    Osc_Init.PLL.PLLN = 50;             /* VCO output = 2 * 50  = 100 MHz */
    Osc_Init.PLL.PLLP = RCC_PLLP_DIV2;  /* SYSCLK     = 100 / 2 = 50 MHz  */
    Osc_Init.PLL.PLLQ = 2;              /* divider for USB/SDIO/RNG clock */
    Clock_Init.ClockType = RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_SYSCLK |
                           RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    Clock_Init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    Clock_Init.AHBCLKDivider = RCC_SYSCLK_DIV1;
    Clock_Init.APB1CLKDivider = RCC_HCLK_DIV2;  /* CAN1 and USART2 are on APB1 */
    Clock_Init.APB2CLKDivider = RCC_HCLK_DIV1;
    flash_latency = 1;
    break;

  case SYS_CLOCK_FREQ_84_MHZ:
    /* SYSCLK 84 MHz, APB1 42 MHz, APB2 84 MHz */
    Osc_Init.PLL.PLLM = 4;
    Osc_Init.PLL.PLLN = 84;
    Osc_Init.PLL.PLLP = RCC_PLLP_DIV2;
    Osc_Init.PLL.PLLQ = 2;
    Clock_Init.ClockType = RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_SYSCLK |
                           RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    Clock_Init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    Clock_Init.AHBCLKDivider = RCC_SYSCLK_DIV1;
    Clock_Init.APB1CLKDivider = RCC_HCLK_DIV2;
    Clock_Init.APB2CLKDivider = RCC_HCLK_DIV1;
    flash_latency = 2;
    break;

  case SYS_CLOCK_FREQ_120_MHZ:
    /* SYSCLK 120 MHz, APB1 30 MHz, APB2 60 MHz */
    Osc_Init.PLL.PLLM = 4;
    Osc_Init.PLL.PLLN = 120;
    Osc_Init.PLL.PLLP = RCC_PLLP_DIV2;
    Osc_Init.PLL.PLLQ = 2;
    Clock_Init.ClockType = RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_SYSCLK |
                           RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    Clock_Init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    Clock_Init.AHBCLKDivider = RCC_SYSCLK_DIV1;
    Clock_Init.APB1CLKDivider = RCC_HCLK_DIV4;
    Clock_Init.APB2CLKDivider = RCC_HCLK_DIV2;
    flash_latency = 3;
    break;

  default:
    return ;  /* unsupported value: keep the current clock */
  }

  /* Apply oscillator and PLL settings */
  if (HAL_RCC_OscConfig(&Osc_Init) != HAL_OK)
  {
    Error_handler();
  }

  /* Switch to the PLL and set bus dividers and Flash wait states */
  if (HAL_RCC_ClockConfig(&Clock_Init, flash_latency) != HAL_OK)
  {
    Error_handler();
  }

  /*Configure the systick timer interrupt frequency (for every 1 ms) */
  uint32_t hclk_freq = HAL_RCC_GetHCLKFreq();
  HAL_SYSTICK_Config(hclk_freq/1000);

  /**Configure the Systick
  */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

/**
  * @brief GPIO Initialization Function (PD12 as push-pull output, for an LED)
  * @note  The pin is configured but not driven anywhere in this program.
  * @param None
  * @retval None
  */
void GPIO_Init(void)
{
  __HAL_RCC_GPIOD_CLK_ENABLE();   /* clock must be on before using the port */
  GPIO_InitTypeDef ledgpio;
  ledgpio.Pin = GPIO_PIN_12;
  ledgpio.Mode = GPIO_MODE_OUTPUT_PP;
  ledgpio.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &ledgpio);
}

/**
  * @brief USART2 Initialization Function (115200 baud, 8 data, no parity, 1 stop)
  * @note  Clock and pin setup is expected in HAL_UART_MspInit().
  * @param None
  * @retval None
  */
void USART2_Init(void) {
  husart2.Instance = USART2;
  husart2.Init.BaudRate = 115200;
  husart2.Init.WordLength = UART_WORDLENGTH_8B;
  husart2.Init.StopBits = UART_STOPBITS_1;
  husart2.Init.Parity = UART_PARITY_NONE;
  husart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  husart2.Init.Mode = UART_MODE_TX_RX;
  if (HAL_UART_Init(&husart2) != HAL_OK )
  {
    //There is a problem
    Error_handler();
  }
}

/**
  * @brief  Initialise CAN1 in loopback mode
  * @note   Clock and pin setup is expected in HAL_CAN_MspInit().
  * @retval None
  */
void CAN1_Init(void){

	hcan1.Instance = CAN1;
	hcan1.Init.Mode = CAN_MODE_LOOPBACK;          /* receive own frames */
	hcan1.Init.AutoBusOff = DISABLE;              /* bus-off recovery is manual */
	hcan1.Init.AutoRetransmission = ENABLE;       /* retry until sent */
	hcan1.Init.AutoWakeUp = DISABLE;              /* wake from sleep by software */
	hcan1.Init.ReceiveFifoLocked = DISABLE;       /* on overrun, newest overwrites */
	hcan1.Init.TimeTriggeredMode = DISABLE;
	hcan1.Init.TransmitFifoPriority = DISABLE;    /* priority set by identifier */

	/*
	 * Bit timing (PCLK1 = 25 MHz):
	 *   time quantum = 16 / 25 MHz          = 0.64 us
	 *   bit time     = (1 + 8 + 1) TQ       = 6.4 us
	 *   bit rate     = 156.25 kbit/s
	 *   sample point = (1 + 8) / 10         = 90 %
	 * Changing the system clock changes the bit rate.
	 */
	hcan1.Init.Prescaler = 16;
	hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
	hcan1.Init.TimeSeg1 = CAN_BS1_8TQ;
	hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;

	if(HAL_CAN_Init(&hcan1) != HAL_OK)
		Error_handler();

}

/**
  * @brief  Send "HELLO" in a standard data frame and report on USART2
  * @retval None
  */
void CAN1_TX(void){

	char msg[50];                  /* UART text buffer */

	CAN_TxHeaderTypeDef TxHeader;

	uint32_t TxMailbox;            /* which of the 3 TX mailboxes was used */

	uint8_t our_message[5] = {'H', 'E', 'L', 'L', 'O'};

	TxHeader.DLC = 5;              /* number of data bytes */
	TxHeader.StdId = 0x65D;        /* 11-bit identifier */
	TxHeader.IDE = CAN_ID_STD;     /* standard (not extended) ID */
	TxHeader.RTR = CAN_RTR_DATA;   /* data frame (not remote frame) */

	/* Place the frame in a free mailbox and request transmission */
	if(HAL_CAN_AddTxMessage(&hcan1, &TxHeader, our_message, &TxMailbox) != HAL_OK)
		Error_handler();

	/* Wait until the mailbox is no longer pending */
	while(HAL_CAN_IsTxMessagePending(&hcan1, TxMailbox));

	sprintf(msg, "Message Transmitted\r\n");
	HAL_UART_Transmit(&husart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}

/**
  * @brief  Read one frame from RX FIFO0 by polling and print it on USART2
  * @retval None
  */
void CAN1_RX(void){

	CAN_RxHeaderTypeDef RxHeader;  /* ID, DLC etc. of the received frame */
	uint8_t rcvd_msg[5];           /* note: no room for a '\0' terminator */

	char msg[50];

	// we are waiting for at least one message in to the RX FIFO0
	while(!HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0));

	/* Copy the header and data out, which frees the FIFO slot */
	if(HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, rcvd_msg) != HAL_OK)
		Error_handler();

	sprintf(msg, "Message Received : %s\r\n", rcvd_msg);
	HAL_UART_Transmit(&husart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}

/**
  * @brief  Configure filter bank 0 to accept every identifier into FIFO0
  * @retval None
  */
void CAN_Filter_Config(void){

	CAN_FilterTypeDef can1_filter_init;

	can1_filter_init.FilterActivation = ENABLE;
	can1_filter_init.FilterBank = 0;
	can1_filter_init.FilterFIFOAssignment = CAN_RX_FIFO0;
	can1_filter_init.FilterIdHigh = 0x0000;
	can1_filter_init.FilterIdLow = 0x0000;
	can1_filter_init.FilterMaskIdHigh = 0x0000;  /* mask 0 = bit is "don't care" */
	can1_filter_init.FilterMaskIdLow = 0x0000;
	can1_filter_init.FilterMode = CAN_FILTERMODE_IDMASK;
	can1_filter_init.FilterScale = CAN_FILTERSCALE_32BIT;

	if(HAL_CAN_ConfigFilter(&hcan1, &can1_filter_init) != HAL_OK)
		Error_handler();
}

/**
  * @brief  Halt here on any HAL error
  * @retval None
  */
void Error_handler(void){
	while(1){

	}
}