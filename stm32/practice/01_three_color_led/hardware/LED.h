#ifndef __LED_H
#define __LED_H
#include "stm32f10x.h"

/*LED：R/G/B - PA0/PA1/PA2*/
#define LED_PORT      GPIOA
#define LED_CLK       RCC_APB2Periph_GPIOA
#define LED_R_PIN     GPIO_Pin_0
#define LED_G_PIN     GPIO_Pin_1
#define LED_B_PIN     GPIO_Pin_2
#define LED_ALL       (LED_R_PIN | LED_G_PIN | LED_B_PIN)

#define LED_RED       0
#define LED_GREEN     1
#define LED_BLUE      2
#define LED_COLOR_NUM 3

void LED_Init(void);
void LED_OFF(void);
void LED_Show(uint8_t color);

#endif
