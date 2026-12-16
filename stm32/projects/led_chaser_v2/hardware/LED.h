#ifndef __LED_H
#define __LED_H

#define LED_ALL (GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5)

#define LED_NUM 6

void LED_Init(void);
void LED_OFF(void);
void LED_Turn(void);
void LED_ChangeDir(void);

#endif
