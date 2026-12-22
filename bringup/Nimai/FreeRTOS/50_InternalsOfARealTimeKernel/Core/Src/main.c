#include "stm32f4xx_hal.h"

#define RED 	(1U << 14)
#define GREEN 	(1U << 12)
#define BLUE 	(1U << 15)
#define ORANGE 	(1U << 13)

#define RED_BIT 	(1U << 28)
#define GREEN_BIT 	(1U << 24)
#define BLUE_BIT 	(1U << 30)
#define ORANGE_BIT 	(1U << 26)

uint32_t orange_stack[40];
uint32_t blue_stack[40];

uint32_t *sp_orange = &orange_stack[40];
uint32_t *sp_blue = &blue_stack[40];

#define GPIOD_CLOCK (1U << 3)

volatile uint32_t tick;
volatile uint32_t _tick;
void GPIO_Init(void);
void SystemClock_Config(void);
void Delays(uint32_t seconds);
void blueOn(void);
void blueOff(void);
void orangeOn(void);
void orangeOff(void);

int orange_main(void){

	while(1){
		orangeOn();
		Delays(1);
		orangeOff();
		Delays(1);
	}
}

int blue_main(void){

	while(1){
		blueOn();
		Delays(1);
		blueOff();
		Delays(1);
	}
}

int main(void)
{

  HAL_Init();

  GPIO_Init();

  // Stack for orange thread
  *(--sp_orange) = (1U << 24);				// xPSR
  *(--sp_orange) = (uint32_t)&orange_main;	// PC
  *(--sp_orange) = 0x0000000DU;				// LR
  *(--sp_orange) = 0x0000000EU;				// R12
  *(--sp_orange) = 0x0000000AU;				// R3
  *(--sp_orange) = 0x0000000EU;				// R2
  *(--sp_orange) = 0x0000000AU; 			// R1
  *(--sp_orange) = 0x0000000DU;				// R0

  // Stack for blue thread
  *(--sp_blue) = (1U << 24);				// xPSR
  *(--sp_blue) = (uint32_t)&blue_main;	// PC
  *(--sp_blue) = 0x0000000BU;				// LR
  *(--sp_blue) = 0x0000000EU;				// R12
  *(--sp_blue) = 0x0000000EU;				// R3
  *(--sp_blue) = 0x0000000EU;				// R2
  *(--sp_blue) = 0x0000000EU; 				// R1
  *(--sp_blue) = 0x0000000FU;				// R0

  while(1){

  }

}

void GPIO_Init(void){

	RCC->AHB1ENR |= GPIOD_CLOCK;
	GPIOD->MODER |= RED_BIT | ORANGE_BIT | BLUE_BIT | GREEN_BIT;
	SystemCoreClockUpdate();
	SysTick_Config(SystemCoreClock/100U);
	__enable_irq();

}

void SysTick_Handler(void){
	++tick;
}

uint32_t getTick(void){
	__disable_irq();
	_tick = tick;
	__enable_irq();

	return _tick;
}

void Delays(uint32_t seconds){
	seconds *= 100;
	uint32_t temp = getTick();
	while((getTick() - temp) < seconds){}
}

void blueOn(void){
	GPIOD->ODR |= BLUE;
}

void blueOff(void){
	GPIOD->ODR = 0U;
}

void orangeOn(void){
	GPIOD->ODR |= ORANGE;
}

void orangeOff(void){
	GPIOD->ODR = 0U;
}
