#include "stm32f10x.h"
#include "Delay.h"
#include "ultrasonic.h"

#define US_TIMEOUT_CNT      30000

void Ultrasonic_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;

	RCC_APB2PeriphClockCmd(US_TRIG_GPIO_CLK, ENABLE);	/* GPIOA 时钟 */
	RCC_APB1PeriphClockCmd(US_TIM_CLK, ENABLE);			/* TIM2 时钟 */

	/* 推挽输出 */
	GPIO_InitStructure.GPIO_Pin = US_TRIG_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(US_TRIG_GPIO, &GPIO_InitStructure);
	GPIO_ResetBits(US_TRIG_GPIO, US_TRIG_PIN);			/* 平时保持低电平 */

	/* 浮空输入 */
	GPIO_InitStructure.GPIO_Pin = US_ECHO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(US_ECHO_GPIO, &GPIO_InitStructure);

	TIM_TimeBaseStructure.TIM_Prescaler = US_PSC;
	TIM_TimeBaseStructure.TIM_Period = 0xFFFF;			/* ARR = 65535 测量时间最大 */
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(US_TIM, &TIM_TimeBaseStructure);
	TIM_Cmd(US_TIM, ENABLE);
}

uint16_t Ultrasonic_GetDistance(void)
{
	uint32_t width;				/* 高电平持续时间 */

	GPIO_SetBits(US_TRIG_GPIO, US_TRIG_PIN);
	Delay_us(10);
	GPIO_ResetBits(US_TRIG_GPIO, US_TRIG_PIN);

	/* 等 Echo 变高（模块开始发波），带超时 */
	TIM_SetCounter(US_TIM, 0);							/* 秒表清零 */
	while (GPIO_ReadInputDataBit(US_ECHO_GPIO, US_ECHO_PIN) == 0)
	{
		if (TIM_GetCounter(US_TIM) > US_TIMEOUT_CNT)	/* 30ms 还没开始 - 放弃 */
		{
			return 0;
		}
	}

	TIM_SetCounter(US_TIM, 0);							/* 重新清零，从这里算脉宽 */
	while (GPIO_ReadInputDataBit(US_ECHO_GPIO, US_ECHO_PIN) == 1)
	{
		if (TIM_GetCounter(US_TIM) > US_TIMEOUT_CNT)
		{
			return 0;									/* 回波太久-超出量程 */
		}
	}
	width = TIM_GetCounter(US_TIM);

	/* 换算成厘米：距离 = 脉宽 × 0.017 cm/µs查阅得知*/
	return (uint16_t)(width * 17 / 1000);
}
