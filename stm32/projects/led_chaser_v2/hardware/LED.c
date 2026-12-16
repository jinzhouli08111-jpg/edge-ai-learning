#include "stm32f10x.h"
#include "LED.h"


static const uint16_t LED_Pin[LED_NUM] = {GPIO_Pin_0, GPIO_Pin_1, GPIO_Pin_2, GPIO_Pin_3, GPIO_Pin_4, GPIO_Pin_5}; /*引脚表*/

static uint8_t LED_Num = 0;		/* 点亮的灯号 */
static uint8_t LED_Dir = 0;		/* 流动方向 0: PA0->PA5   1: PA5->PA0 */

void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	/* 上电初始化 */
	LED_Num = 0;
	LED_Dir = 0;
	LED_OFF();
	GPIO_ResetBits(GPIOA, LED_Pin[LED_Num]);
}


void LED_OFF(void)
{
	GPIO_SetBits(GPIOA, LED_ALL);
}

/**
 * @brief  流水灯走一步：按当前方向算出下一只灯号并显示
 * @note   +LED_NUM-1 再对 LED_NUM 取模，等价于"-1 后循环"，
 *          跑飞。
 */
void LED_Turn(void)				/*取余可以卡死在1-5的循环中*/
{
	if (LED_Dir == 0)
	{
		LED_Num = (LED_Num + 1) % LED_NUM;				/* 正转：PA0 -> PA5 */
	}
	else
	{
		if (LED_Num == 0)
		{
			LED_Num = LED_NUM - 1;      /* 0 退到 5 */
		}
		else
		{
			LED_Num = LED_Num - 1;      /* 其它正常减 1 */
		}
		/* 反转：PA5 -> PA0 因为是 uint8_t 储存上线256且无符号，-1在0处会变成255，灯乱亮 */
	}

	LED_OFF();
	GPIO_ResetBits(GPIOA, LED_Pin[LED_Num]);
}

/*切换流动方向*/
void LED_ChangeDir(void)
{
	LED_Dir = !LED_Dir;
}