#include "stm32f10x.h"
#include "Delay.h"

/* 按键号标志：0 表示没有按键事件，1/2 表示按键1/按键2 刚刚被按下。中断里写、主循环里读*/
static volatile uint8_t KeyNumFlag = 0;

void Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	EXTI_InitTypeDef EXTI_InitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;					/* 上拉输入 */
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);

	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);	/* PB1-EXTI1  */
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource11);/* PB11-EXTI11 */

	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;		/* 下降沿触发 */
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;

	EXTI_InitStruct.EXTI_Line = EXTI_Line1;						/* 按键1 */
	EXTI_Init(&EXTI_InitStruct);

	EXTI_InitStruct.EXTI_Line = EXTI_Line11;					/* 按键2 */
	EXTI_Init(&EXTI_InitStruct);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitStruct.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;		/* 抢占优先级 */
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;				/* 响应优先级 */
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);

	NVIC_InitStruct.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_Init(&NVIC_InitStruct);
}

void EXTI1_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line1) != RESET)
	{
		KeyNumFlag = 1;								/* 标志按键1被按*/
		EXTI_ClearITPendingBit(EXTI_Line1);			/*清除中断*/
	}
}

void EXTI15_10_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line11) != RESET)
	{
		KeyNumFlag = 2;	
		EXTI_ClearITPendingBit(EXTI_Line11);
	}
}

uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;					/*默认*/

	if (KeyNumFlag == 1)
	{
		KeyNumFlag = 0;					/*清标志*/
		Delay_ms(20);					/*消抖*/

		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)	/*确认按下*/
		{
			while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0);	/*等松手*/
			KeyNum = 1;
		}
	}
	else if (KeyNumFlag == 2)
	{
		KeyNumFlag = 0;
		Delay_ms(20);

		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
		{
			while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);
			KeyNum = 2;
		}
	}

	return KeyNum;
}
