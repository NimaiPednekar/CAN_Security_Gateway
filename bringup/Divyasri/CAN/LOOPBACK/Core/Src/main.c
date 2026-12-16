// created on 14-12-2026

#include "stm32f4xx_hal.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

void SystemClock_Config_HSE(uint8_t clock_freq);
void Error_handler(void);
void USART2_Init(void);
void CAN1_Init(void);
void GPIO_Init(void);
void CAN1_TX(void);
void CAN1_RX(void);
void CAN_Filter_Config(void);// hardware acceptance filter

UART_HandleTypeDef husart2;
CAN_HandleTypeDef hcan1;

int main(){

	HAL_Init();
	SystemClock_Config_HSE(SYS_CLOCK_FREQ_50_MHZ); //setting system clock to 50MHz via HSE + PLL
	GPIO_Init();
	USART2_Init();

	CAN1_Init();
	CAN_Filter_Config();

	if(HAL_CAN_Start(&hcan1) != HAL_OK)
		Error_handler();

	CAN1_TX();

	CAN1_RX();

	while(1);
	return 0;
}

//system clock configurations
void SystemClock_Config_HSE(uint8_t clock_freq)
{
  RCC_OscInitTypeDef Osc_Init;// Oscillator configuration struct (HSE, LSE, PLL)
  RCC_ClkInitTypeDef Clock_Init;//// Bus clock source
  uint8_t flash_latency=0; // Flash wait-state count required for target SYSCLK

  Osc_Init.OscillatorType = RCC_OSCILLATORTYPE_HSE ;
  Osc_Init.HSEState = RCC_HSE_ON; //Turn on HSE
  Osc_Init.PLL.PLLState = RCC_PLL_ON; //Enable main PLL
  Osc_Init.PLL.PLLSource = RCC_PLLSOURCE_HSE;// feed HSE into PLL input

  // Select PLL/divider parameters based on requested frequency
  switch(clock_freq) {
  case SYS_CLOCK_FREQ_50_MHZ:// 50 MHz system clock preset
    Osc_Init.PLL.PLLM = 4; // Divide HSE input by 4 to feed VCO
    Osc_Init.PLL.PLLN = 50;// Multiply VCO input by 50
    Osc_Init.PLL.PLLP = RCC_PLLP_DIV2;// Divide VCO output by 2 for SYSCLK (50 MHz)
    Osc_Init.PLL.PLLQ = 2; // Divide VCO output by 2 for 48 MHz/USB/SDIO clock domain
    Clock_Init.ClockType = RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_SYSCLK |
                           RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    Clock_Init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    Clock_Init.AHBCLKDivider = RCC_SYSCLK_DIV1;// HCLK = SYSCLK / 1 = 50 MHz
    Clock_Init.APB1CLKDivider = RCC_HCLK_DIV2;// PCLK1 = HCLK / 2 = 25 MHz
    Clock_Init.APB2CLKDivider = RCC_HCLK_DIV1;
    flash_latency = 1;// PCLK2 = HCLK / 1 = 50 MHz
    break;

  case SYS_CLOCK_FREQ_84_MHZ:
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
    return ;
  }

  if (HAL_RCC_OscConfig(&Osc_Init) != HAL_OK)// Apply HSE and PLL configuration
  {
    Error_handler();
  }

  if (HAL_RCC_ClockConfig(&Clock_Init, flash_latency) != HAL_OK)// Apply SYSCLK, AHB, APB dividers, and Flash latency
  {
    Error_handler();
  }

  /*Configure the systick timer interrupt frequency (for every 1 ms) */
  uint32_t hclk_freq = HAL_RCC_GetHCLKFreq();// Read current AHB bus frequency (HCLK) in Hz
  HAL_SYSTICK_Config(hclk_freq/1000);// Load SysTick reload value for a 1 ms tick interval

  /**Configure the Systick
  */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);// Drive SysTick directly from HCLK (no /8 prescaler)

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);// Set SysTick interrupt priority to highest (preempt 0, sub 0)
}

//GPIO initialization
void GPIO_Init(void)
{
  __HAL_RCC_GPIOD_CLK_ENABLE();
  GPIO_InitTypeDef ledgpio;
  ledgpio.Pin = GPIO_PIN_12;
  ledgpio.Mode = GPIO_MODE_OUTPUT_PP;
  ledgpio.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &ledgpio);
}

//USART initialization
void USART2_Init(void) {
  husart2.Instance = USART2;
  husart2.Init.BaudRate = 115200;
  husart2.Init.WordLength = UART_WORDLENGTH_8B;// Use 8 data bits per frame
  husart2.Init.StopBits = UART_STOPBITS_1;// Use 1 stop bit
  husart2.Init.Parity = UART_PARITY_NONE;// Disable parity bit
  husart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;// Disable RTS/CTS hardware flow control
  husart2.Init.Mode = UART_MODE_TX_RX;// Enable both transmitter and receiver
  if (HAL_UART_Init(&husart2) != HAL_OK )
  {

    Error_handler();
  }
}
//CAN initialization
void CAN1_Init(void){

	hcan1.Instance = CAN1;
	hcan1.Init.Mode = CAN_MODE_LOOPBACK;//(TX routed to RX internally)
	hcan1.Init.AutoBusOff = DISABLE;
	hcan1.Init.AutoRetransmission = ENABLE;// Automatically retransmit frames that lose arbitration or get NACKed
	hcan1.Init.AutoWakeUp = DISABLE;// Keep CAN asleep until woken by software
	hcan1.Init.ReceiveFifoLocked = DISABLE;// Allow new incoming frames to overwrite oldest when FIFO is full
	hcan1.Init.TimeTriggeredMode = DISABLE;
	hcan1.Init.TransmitFifoPriority = DISABLE;// Send TX mailboxes based on CAN identifier priority

	// Settings related to CAN bit timings
	hcan1.Init.Prescaler = 16;// Divide APB1 clock (PCLK1) by 16 to form time quantum (TQ)
	hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;// Allows resynchronization jump up to 1 TQ
	hcan1.Init.TimeSeg1 = CAN_BS1_8TQ;// Set bit segment 1 (PROP_SEG + PHASE_SEG1) to 8 TQ
	hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;// Set bit segment 2 (PHASE_SEG2) to 1 TQ

	if(HAL_CAN_Init(&hcan1) != HAL_OK)
		Error_handler();

}

void CAN1_TX(void){

	char msg[50];

	CAN_TxHeaderTypeDef TxHeader;

	uint32_t TxMailbox;//structure for holding CAN frame

	uint8_t our_message[5] = {'H', 'E', 'L', 'L', 'O'};

	TxHeader.DLC = 5;//data length code
	TxHeader.StdId = 0x65D;// 11 -bit standard indentifier
	TxHeader.IDE = CAN_ID_STD; //select 11-bit ID
	TxHeader.RTR = CAN_RTR_DATA;// Send a data frame

	if(HAL_CAN_AddTxMessage(&hcan1, &TxHeader, our_message, &TxMailbox) != HAL_OK)
		Error_handler();

	while(HAL_CAN_IsTxMessagePending(&hcan1, TxMailbox));// Wait until the queued frame is no longer pending

	sprintf(msg, "Message Transmitted\r\n");
	HAL_UART_Transmit(&husart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);// Send confirmation over USART2
}

void CAN1_RX(void){

	CAN_RxHeaderTypeDef RxHeader;// Structure receiving frame metadata
	uint8_t rcvd_msg[5];

	char msg[50];

	// we are waiting for at least one message in to the RX FIFO0
	while(!HAL_CAN_GetRxFifoFillLevel(&hcan1, CAN_RX_FIFO0));

	if(HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, rcvd_msg) != HAL_OK)//// Read one message from RX FIFO0
		Error_handler();

	sprintf(msg, "Message Received : %s\r\n", rcvd_msg);
	HAL_UART_Transmit(&husart2, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}

void CAN_Filter_Config(void){

	CAN_FilterTypeDef can1_filter_init;

	can1_filter_init.FilterActivation = ENABLE;//enable filter bank
	can1_filter_init.FilterBank = 0;//select filter bank 0
	can1_filter_init.FilterFIFOAssignment = CAN_RX_FIFO0;// Route matching frames to RX FIFO0
	can1_filter_init.FilterIdHigh = 0x0000;
	can1_filter_init.FilterIdLow = 0x0000;
	can1_filter_init.FilterMaskIdHigh = 0x0000;
	can1_filter_init.FilterMaskIdLow = 0x0000;
	can1_filter_init.FilterMode = CAN_FILTERMODE_IDMASK;
	can1_filter_init.FilterScale = CAN_FILTERSCALE_32BIT;

	if(HAL_CAN_ConfigFilter(&hcan1, &can1_filter_init) != HAL_OK)//apply filter settings
		Error_handler();
}

void Error_handler(void){
	while(1){

	}
}
