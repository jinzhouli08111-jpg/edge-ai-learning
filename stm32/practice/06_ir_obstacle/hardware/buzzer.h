#ifndef __BUZZER_H
#define __BUZZER_H
#include "stm32f10x.h"

#define BUZZER_GPIO         GPIOA
#define BUZZER_GPIO_CLK     RCC_APB2Periph_GPIOA
#define BUZZER_PIN          GPIO_Pin_6          /* PA6 */


/*低电平触发*/
#define BUZZER_ACTIVE_LOW   1

void Buzzer_Init(void);                 /* 初始化 */
void Buzzer_Ctrl(uint8_t on);           /* on = 1 响，on = 0 停 */

#endif
