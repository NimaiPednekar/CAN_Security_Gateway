#ifndef REG_H
#define REG_H

//RCC Base 0x40023800
#define RCC_AHB1ENR   (*(volatile unsigned int *)(0x40023800 + 0x30))
#define RCC_APB2ENR   (*(volatile unsigned int *)(0x40023800 + 0x44))

// GPIOB (base 0x40020400)
#define GPIOB_MODER   (*(volatile unsigned int *)(0x40020400 + 0x00))
#define GPIOB_PUPDR   (*(volatile unsigned int *)(0x40020400 + 0x0C))
#define GPIOB_IDR     (*(volatile unsigned int *)(0x40020400 + 0x10))
#define GPIOB_BSRR    (*(volatile unsigned int *)(0x40020400 + 0x18))

//GPIOC (base 0x40020800)
#define GPIOC_MODER   (*(volatile unsigned int *)(0x40020800 + 0x00))
#define GPIOC_PUPDR   (*(volatile unsigned int *)(0x40020800 + 0x0C))
#define GPIOC_IDR     (*(volatile unsigned int *)(0x40020800 + 0x10))

//SYSCFG (base 0x40013800)
#define SYSCFG_EXTICR1 (*(volatile unsigned int *)(0x40013800 + 0x08))

//EXTI (base 0x40013C00)
#define EXTI_IMR      (*(volatile unsigned int *)(0x40013C00 + 0x00))
#define EXTI_RTSR     (*(volatile unsigned int *)(0x40013C00 + 0x08))
#define EXTI_FTSR     (*(volatile unsigned int *)(0x40013C00 + 0x0C))
#define EXTI_PR       (*(volatile unsigned int *)(0x40013C00 + 0x14))

#define NVIC_ISER0    (*(volatile unsigned int *)(0xE000E100))

#endif
