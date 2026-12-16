#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "key.h"

uint8_t Keystore;
uint8_t flag;

int main(void)
{	
	LED__Init();
	Key_Init();
	
	while(1)
	{
		Keystore = Key_GetNum();
		if(Keystore == 1)
		{
			flag =! flag;
		}
		if(flag == 1)
		{
			LED_ON();
		}
		else
		{
			LED_OFF();
		}
		if(Keystore == 2)
		{
			LED_OFF();
		}
	

	}
}
