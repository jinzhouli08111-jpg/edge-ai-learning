#ifndef __IR_H
#define __IR_H
#include "stm32f10x.h"

#define IR_GPIO             GPIOA
#define IR_GPIO_CLK         RCC_APB2Periph_GPIOA
#define IR_GPIO_PIN         GPIO_Pin_7          /* PA7 */


#define IR_DO_ACTIVE_LOW    1  /*写这个是因为刚开始运行的时候蜂鸣器一直狂响，排错的时候留下的，最后发现是电平。*/


void Ir_Init(void);                 /* 把 DO 引脚配成上拉输入 */
uint8_t Ir_Detected(void);          /* 1 = 前方有遮挡，0 = 无遮挡 */

#endif
