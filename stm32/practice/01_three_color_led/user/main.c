#include "stm32f10x.h"		// Device header
#include "Delay.h"
#include "LED.h"
#include "key.h"

#define STATE_OFF   0				/*熄灭*/
#define STATE_ON    1				/*常亮红色*/
#define STATE_BLINK 2				/*三色循环闪烁*/ /*三种状态*/
#define BLINK_MS    500				/*每种颜色保持时间*/

int main(void)
{
	uint8_t Keystore;
	uint8_t State = STATE_OFF;		/*上电默认熄灭*/
	uint8_t color = LED_RED;		/*当前颜色*/
	uint32_t elapsed = 0;			/*当前颜色保持时间*/

	LED_Init();
	Key_Init();

	while (1)
	{
		Keystore = Key_GetNum();

		if (Keystore == 1)					/*按键A：灯亮 / 灯灭切换*/
		{
			if (State == STATE_OFF)
			{
				State = STATE_ON;
				color = LED_RED;
				LED_Show(color);			/*亮红*/
			}
			else
			{
				State = STATE_OFF;
				LED_OFF();
			}
			elapsed = 0;
		}

		if (Keystore == 2)					/*按键B三色循环闪烁*/
		{
			State = STATE_BLINK;
			color = (color + 1) % LED_COLOR_NUM;	/*红 -> 绿*/
			LED_Show(color);
			elapsed = 0;
		}

		Delay_ms(10);
		elapsed += 10;

		if (State == STATE_BLINK && elapsed >= BLINK_MS)
		{
			elapsed = 0;
			color = (color + 1) % LED_COLOR_NUM;	/* 绿->蓝->红->绿 循环 */
			LED_Show(color);
		}
	}
}
