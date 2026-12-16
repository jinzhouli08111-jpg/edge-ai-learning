#ifndef __POT_H
#define __POT_H
#include "stm32f10x.h"

#define POT_ADC             ADC1
#define POT_ADC_CLK         RCC_APB2Periph_ADC1
#define POT_ADC_CHANNEL     ADC_Channel_7       /* PA7 = ADC1_IN7 */
#define POT_GPIO            GPIOA
#define POT_GPIO_CLK        RCC_APB2Periph_GPIOA
#define POT_GPIO_PIN        GPIO_Pin_7

void Pot_Init(void);                /* 初始化 ADC */
uint16_t Pot_Read(void);            /* 读一次电位器 */

#endif
