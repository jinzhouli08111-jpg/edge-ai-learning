/*

主函数调用各个分装的库函数
做了10ms的分割延迟保持手感，代替delay(2000)，否则会有延迟，按键的相应要到下一次循环

 */

#include "stm32f10x.h"		// Device header
#include "Delay.h"
#include "LED.h"
#include "key.h"


uint16_t RateDelay[3] = {500, 1000, 2000};

int main(void)
{
	uint8_t Keystore;
	uint8_t rate = 0;
	uint32_t elapsed = 0;		/* 距离上一次移动已经过去的毫秒数 */

	LED_Init();					
	Key_Init();					

	while (1)
	{
		
		Keystore = Key_GetNum();

		
		if (Keystore == 1)		/*转向*/
		{
			LED_ChangeDir();	
		}

		if (Keystore == 2)		/*换挡*/
		{
			rate++;
			if (rate >= 3)		
			{
				rate = 0;
			}
		}

		/*分割延迟保持手感*/
		Delay_ms(10);
		elapsed += 10;

		if (elapsed >= RateDelay[rate])
		{
			elapsed = 0;
			LED_Turn();			
		}
	}
}
