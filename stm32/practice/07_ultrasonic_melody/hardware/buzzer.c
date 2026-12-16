#include "stm32f10x.h"
#include "buzzer.h"


void Buzzer_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;

	RCC_APB1PeriphClockCmd(BUZZER_TIM_CLK, ENABLE);		/* TIM3 在 APB1 */
	RCC_APB2PeriphClockCmd(BUZZER_GPIO_CLK, ENABLE);	/* GPIO 在 APB2 */

	GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(BUZZER_GPIO, &GPIO_InitStructure);

	TIM_TimeBaseStructure.TIM_Prescaler = BUZZER_PSC;
	TIM_TimeBaseStructure.TIM_Period = 1000 - 1;
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(BUZZER_TIM, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OC1Init(BUZZER_TIM, &TIM_OCInitStructure);

	TIM_OC1PreloadConfig(BUZZER_TIM, TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(BUZZER_TIM, ENABLE);
	TIM_Cmd(BUZZER_TIM, ENABLE);							/* 启动定时器 */

	Buzzer_Off();
}

void Buzzer_SetFreq(uint16_t freq)
{
	uint32_t period;

	if (freq == 0)
	{
		Buzzer_Off();
		return;
	}

	period = 1000000 / freq;			/* 1MHz 计数 - 一个周期多少个数 */

	TIM_SetAutoreload(BUZZER_TIM, period - 1);		/* ARR决定频率 */
	TIM_SetCompare1(BUZZER_TIM, period / 2);		/* CCR50%占空比，最响 */
}

void Buzzer_Off(void)
{
	TIM_SetCompare1(BUZZER_TIM, 0);
}
