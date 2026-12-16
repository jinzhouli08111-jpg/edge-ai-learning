#include "stm32f10x.h"
#include "buzzer.h"

void Buzzer_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(BUZZER_GPIO_CLK, ENABLE);

	GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(BUZZER_GPIO, &GPIO_InitStructure);

	Buzzer_Ctrl(0);										/* 上电先静音 */
}

void Buzzer_Ctrl(uint8_t on)
{
#if BUZZER_ACTIVE_LOW
	/* 低电平触发 */
	if (on) GPIO_ResetBits(BUZZER_GPIO, BUZZER_PIN);
	else    GPIO_SetBits(BUZZER_GPIO, BUZZER_PIN);
#else
	/* 高电平触发 */
	if (on) GPIO_SetBits(BUZZER_GPIO, BUZZER_PIN);
	else    GPIO_ResetBits(BUZZER_GPIO, BUZZER_PIN);
#endif
}
