#ifndef __LED_H
#define __LED_H
#include "stm32f10x.h"

#define LED_GPIO            GPIOA
#define LED_GPIO_CLK        RCC_APB2Periph_GPIOA
#define LED_RED_PIN         GPIO_Pin_1
#define LED_GREEN_PIN       GPIO_Pin_0

#define LED_ACTIVE_LOW      1

void Led_Init(void);                    /* 初始化熄灭 */
void Led_Red_Ctrl(uint8_t on); 
void Led_Green_Ctrl(uint8_t on);

#endif
