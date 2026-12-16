#include "stm32f10x.h"
#include "LED.h"

static const uint16_t LED_ColorPin[LED_COLOR_NUM] = {LED_R_PIN, LED_G_PIN, LED_B_PIN};

void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;

	RCC_APB2PeriphClockCmd(LED_CLK, ENABLE);
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = LED_ALL;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LED_PORT, &GPIO_InitStruct);

	LED_OFF();
}

void LED_OFF(void)
{
	GPIO_ResetBits(LED_PORT, LED_ALL);
}

void LED_Show(uint8_t color)
{
	LED_OFF();                                      /* 全灭避免混色 */
	GPIO_SetBits(LED_PORT, LED_ColorPin[color]);  /* 再点亮下一色 */
}
