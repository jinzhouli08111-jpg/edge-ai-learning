#ifndef __KEY_H
#define __KEY_H
#include "stm32f10x.h"

/* 按键 A-加档 按键 B-减档*/
#define KEY_A_GPIO_PORT   GPIOA
#define KEY_A_GPIO_PIN    GPIO_Pin_2
#define KEY_A_PIN_SOURCE  GPIO_PinSource2
#define KEY_A_EXTI_LINE   EXTI_Line2
#define KEY_A_IRQn        EXTI2_IRQn

#define KEY_B_GPIO_PORT   GPIOA
#define KEY_B_GPIO_PIN    GPIO_Pin_0
#define KEY_B_PIN_SOURCE  GPIO_PinSource0
#define KEY_B_EXTI_LINE   EXTI_Line0
#define KEY_B_IRQn        EXTI0_IRQn

#define KEY_GPIO_CLK      RCC_APB2Periph_GPIOA

void Key_Init(void);
uint8_t Key_GetNum(void);       /* 0 无按键，1 按键A(加)，2 按键B(减) */
#endif
