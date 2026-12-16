#ifndef __ULTRASONIC_H
#define __ULTRASONIC_H
#include "stm32f10x.h"

#define US_TRIG_GPIO        GPIOA
#define US_TRIG_PIN         GPIO_Pin_11         /* PA11输出触发脉冲 */
#define US_TRIG_GPIO_CLK    RCC_APB2Periph_GPIOA

#define US_ECHO_GPIO        GPIOA
#define US_ECHO_PIN         GPIO_Pin_8          /* PA8输入回波脉宽 */

#define US_TIM              TIM2
#define US_TIM_CLK          RCC_APB1Periph_TIM2
#define US_PSC              (72 - 1)            /* 72MHz */

void Ultrasonic_Init(void);
uint16_t Ultrasonic_GetDistance(void);          /* 返回距离 0表示没测到 */

#endif
