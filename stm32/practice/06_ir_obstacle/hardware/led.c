#include "stm32f10x.h"
#include "led.h"

void Led_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(LED_GPIO_CLK, ENABLE);

	GPIO_InitStructure.GPIO_Pin = LED_RED_PIN | LED_GREEN_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LED_GPIO, &GPIO_InitStructure);

	Led_Red_Ctrl(0);
	Led_Green_Ctrl(0);
}

void Led_Red_Ctrl(uint8_t on)
{
#if LED_ACTIVE_LOW
	if (on) GPIO_ResetBits(LED_GPIO, LED_RED_PIN);		/* 低电平点亮 */
	else    GPIO_SetBits(LED_GPIO, LED_RED_PIN);
#else
	if (on) GPIO_SetBits(LED_GPIO, LED_RED_PIN);		/* 高电平点亮 */
	else    GPIO_ResetBits(LED_GPIO, LED_RED_PIN);
#endif
}

void Led_Green_Ctrl(uint8_t on)
{
#if LED_ACTIVE_LOW
	if (on) GPIO_ResetBits(LED_GPIO, LED_GREEN_PIN);
	else    GPIO_SetBits(LED_GPIO, LED_GREEN_PIN);
#else
	if (on) GPIO_SetBits(LED_GPIO, LED_GREEN_PIN);
	else    GPIO_ResetBits(LED_GPIO, LED_GREEN_PIN);
#endif
}
