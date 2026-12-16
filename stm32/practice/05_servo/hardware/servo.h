#ifndef __SERVO_H
#define __SERVO_H
#include "stm32f10x.h"

#define SERVO_TIM          TIM3
#define SERVO_TIM_CLK      RCC_APB1Periph_TIM3
#define SERVO_GPIO         GPIOA
#define SERVO_GPIO_CLK     RCC_APB2Periph_GPIOA
#define SERVO_PIN          GPIO_Pin_6
#define SERVO_PSC          (72 - 1)

#define SERVO_PERIOD_US    20000               /*psc72 - period20k - 50Hz*/
#define SERVO_MIN_US       500                 /* 0 脉宽*/
#define SERVO_MAX_US       2500                /* 180 脉宽*/
#define SERVO_ANGLE_MAX    180                 /* 最大角度 */

void Servo_Init(void);                  /* 初始化 */
void Servo_SetPulse(uint16_t us);       /*脉宽 SERVO_MIN_US ~ SERVO_MAX_US */
void Servo_SetAngle(uint16_t angle);    /* 角度 0 ~ SERVO_ANGLE_MAX */

#endif
