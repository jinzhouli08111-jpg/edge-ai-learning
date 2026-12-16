#ifndef __BUZZER_H
#define __BUZZER_H
#include "stm32f10x.h"

#define BUZZER_TIM          TIM3
#define BUZZER_TIM_CLK      RCC_APB1Periph_TIM3
#define BUZZER_GPIO         GPIOA
#define BUZZER_GPIO_CLK     RCC_APB2Periph_GPIOA
#define BUZZER_PIN          GPIO_Pin_6          /* PA6 = TIM3_CH1 */
#define BUZZER_PSC          (72 - 1)            /* 72MHz / 72 = 1MHz 计数 */

void Buzzer_Init(void);                     /* 初始静音 */
void Buzzer_SetFreq(uint16_t freq);         /* 发出的声音 */
void Buzzer_Off(void);                      /* 静音 */

#endif
