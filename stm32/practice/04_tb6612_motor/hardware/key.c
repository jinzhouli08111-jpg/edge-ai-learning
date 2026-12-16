#include "stm32f10x.h"
#include "Delay.h"
#include "key.h"

static volatile uint8_t KeyNumFlag = 0;

#define KEY_A_DOWN  (GPIO_ReadInputDataBit(KEY_A_GPIO_PORT, KEY_A_GPIO_PIN) == 0)
#define KEY_B_DOWN  (GPIO_ReadInputDataBit(KEY_B_GPIO_PORT, KEY_B_GPIO_PIN) == 0)

void Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	EXTI_InitTypeDef EXTI_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB2PeriphClockCmd(KEY_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = KEY_A_GPIO_PIN | KEY_B_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(KEY_A_GPIO_PORT, &GPIO_InitStructure);

	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, KEY_A_PIN_SOURCE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, KEY_B_PIN_SOURCE);

	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;

	EXTI_InitStructure.EXTI_Line = KEY_A_EXTI_LINE;		/* EXTI_Line2 */
	EXTI_Init(&EXTI_InitStructure);
	EXTI_InitStructure.EXTI_Line = KEY_B_EXTI_LINE;		/* EXTI_Line0 */
	EXTI_Init(&EXTI_InitStructure);

	/* NVIC：PA2 和 PA0 是不共用的两个向量 */
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

	NVIC_InitStructure.NVIC_IRQChannel = KEY_A_IRQn;	/* EXTI2_IRQn */
	NVIC_Init(&NVIC_InitStructure);
	NVIC_InitStructure.NVIC_IRQChannel = KEY_B_IRQn;	/* EXTI0_IRQn */
	NVIC_Init(&NVIC_InitStructure);
}

/* 按键A（PA2）→ EXTI2 */
void EXTI2_IRQHandler(void)
{
	if (EXTI_GetITStatus(KEY_A_EXTI_LINE) != RESET)
	{
		KeyNumFlag = 1;
		EXTI_ClearITPendingBit(KEY_A_EXTI_LINE);		/* 不清会反复进中断 */
	}
}

/* 按键B（PA0）→ EXTI0 */
void EXTI0_IRQHandler(void)
{
	if (EXTI_GetITStatus(KEY_B_EXTI_LINE) != RESET)
	{
		KeyNumFlag = 2;
		EXTI_ClearITPendingBit(KEY_B_EXTI_LINE);
	}
}

uint8_t Key_GetNum(void)			/* 消抖 + 等松手都在这里 */
{
	uint8_t KeyNum = 0;

	if (KeyNumFlag == 1)						/* 按键A：加档 */
	{
		KeyNumFlag = 0;
		Delay_ms(20);
		if (KEY_A_DOWN) { while (KEY_A_DOWN); KeyNum = 1; }
	}
	else if (KeyNumFlag == 2)					/* 按键B：减档 */
	{
		KeyNumFlag = 0;
		Delay_ms(20);
		if (KEY_B_DOWN) { while (KEY_B_DOWN); KeyNum = 2; }
	}
	return KeyNum;
}
