#include "stm32f10x.h"
#include "motor.h"

void Motor_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;

	RCC_APB1PeriphClockCmd(MOTOR_TIM_CLK, ENABLE);					/* TIM3 - A06*/
	RCC_APB2PeriphClockCmd(MOTOR_GPIO_CLK | MOTOR_OTHER_GPIO_CLK, ENABLE);

	GPIO_InitStructure.GPIO_Pin = MOTOR_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(MOTOR_GPIO, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = MOTOR_AIN1_PIN | MOTOR_AIN2_PIN | MOTOR_STBY_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(MOTOR_OTHER_GPIO, &GPIO_InitStructure);

	TIM_TimeBaseStructure.TIM_Prescaler = MOTOR_PSC - 1;
	TIM_TimeBaseStructure.TIM_Period = MOTOR_SPEEDMAX - 1;
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(MOTOR_TIM, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_Pulse = 0;			/*占空比0 上机电机不转*/
	TIM_OC1Init(MOTOR_TIM, &TIM_OCInitStructure);

	TIM_OC1PreloadConfig(MOTOR_TIM, TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(MOTOR_TIM, ENABLE);
	TIM_Cmd(MOTOR_TIM, ENABLE);

	Motor_Move();											/* AIN1=1, AIN2=0 */
	GPIO_SetBits(MOTOR_OTHER_GPIO, MOTOR_STBY_PIN);				/* STBY 拉高才工作 */
	Motor_Stop();												/* 上电先停 */
}

void Motor_SetSpeed(uint16_t speed)
{
	if (speed > MOTOR_SPEEDMAX)
	{
		speed = MOTOR_SPEEDMAX;		/* 限速 防止炸掉 */
	}
	TIM_SetCompare1(MOTOR_TIM, speed);					/* 写 CCR1 */
}

void Motor_Stop(void)
{ 
	TIM_SetCompare1(MOTOR_TIM, 0); 
}

void Motor_Move(void) 
{ 
	GPIO_SetBits(MOTOR_OTHER_GPIO, MOTOR_AIN1_PIN);
    GPIO_ResetBits(MOTOR_OTHER_GPIO, MOTOR_AIN2_PIN);
}
