#ifndef __MOTOR_H
#define __MOTOR_H
#include "stm32f10x.h"

/*基础配置*/
#define MOTOR_TIM        TIM3
#define MOTOR_TIM_CLK    RCC_APB1Periph_TIM3
#define MOTOR_GPIO       GPIOA
#define MOTOR_GPIO_CLK   RCC_APB2Periph_GPIOA
#define MOTOR_PIN        GPIO_Pin_6
#define MOTOR_PSC        8

/* 方向 */
#define MOTOR_OTHER_GPIO      GPIOB
#define MOTOR_OTHER_GPIO_CLK  RCC_APB2Periph_GPIOB
#define MOTOR_AIN1_PIN       GPIO_Pin_0      /* PB0  */
#define MOTOR_AIN2_PIN       GPIO_Pin_10     /* PB10 */
#define MOTOR_STBY_PIN       GPIO_Pin_12     /* PB12 */

#define MOTOR_SPEEDMAX        600             /* 转速 0~600 */

void Motor_Init(void);
void Motor_SetSpeed(uint16_t speed);
void Motor_Stop(void);
void Motor_Move(void);

#endif
