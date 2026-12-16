#include "stm32f10x.h"
#include "servo.h"

void Servo_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;

	RCC_APB1PeriphClockCmd(SERVO_TIM_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(SERVO_GPIO_CLK, ENABLE);

	GPIO_InitStructure.GPIO_Pin = SERVO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(SERVO_GPIO, &GPIO_InitStructure);

	TIM_TimeBaseStructure.TIM_Prescaler = SERVO_PSC;
	TIM_TimeBaseStructure.TIM_Period = SERVO_PERIOD_US - 1;
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(SERVO_TIM, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_Pulse = SERVO_MIN_US;		/* 初始 0 */
	TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);

	TIM_OC1PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);	/* 影子寄存器，不产生抖动 */
	TIM_ARRPreloadConfig(SERVO_TIM, ENABLE);
	TIM_Cmd(SERVO_TIM, ENABLE);								/* 启动，开始输出50Hz */

	Servo_SetPulse(SERVO_MIN_US);							/* 上电停在0 */
}

void Servo_SetPulse(uint16_t us)
{
	if (us < SERVO_MIN_US)
	{
		us = SERVO_MIN_US;			/* 限幅 */
	}
	if (us > SERVO_MAX_US)
	{
		us = SERVO_MAX_US;
	}

	TIM_SetCompare1(SERVO_TIM, us);		/* 写CCR1 */
}

void Servo_SetAngle(uint16_t angle)
{

	if (angle > SERVO_ANGLE_MAX)
	{
		angle = SERVO_ANGLE_MAX;
	}
	
	Servo_SetPulse(angle);
}
