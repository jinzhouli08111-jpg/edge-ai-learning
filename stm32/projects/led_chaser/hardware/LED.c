#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "key.h"

uint8_t rate = 2;
uint8_t Keystoreled;
int LED(void)
{
	while(1)
	{
		Keystoreled = Key_GetNum();
		if(Keystoreled == 1)
		{
			rate = rate/2;
			if(rate == 0.5)
			{
				rate = 2;
			}
		}
	}
}
void LED__Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_0 |GPIO_Pin_1 |GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5);
	
}

void LED_ON(void)
{
	
	GPIO_Write(GPIOA, ~0x0001);
	Delay_ms(50);
	GPIO_Write(GPIOA, ~0x0002);
	Delay_ms(50);
	GPIO_Write(GPIOA, ~0x0004);
	Delay_ms(50);
	GPIO_Write(GPIOA, ~0x0008);
	Delay_ms(50);
	GPIO_Write(GPIOA, ~0x00010);
	Delay_ms(50);
	GPIO_Write(GPIOA, ~0x00020);
	Delay_ms(50);

}
void LED_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_0 |GPIO_Pin_1 |GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5);
	
}

void LED_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_0 |GPIO_Pin_1 |GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5) == 0)
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_0 |GPIO_Pin_1 |GPIO_Pin_2 |GPIO_Pin_3 |GPIO_Pin_4 |GPIO_Pin_5);
	}
	else
	{
		GPIO_Write(GPIOA, ~0x0001);
		Delay_ms(50);
		GPIO_Write(GPIOA, ~0x0002);
		Delay_ms(50);
		GPIO_Write(GPIOA, ~0x0004);
		Delay_ms(50);
		GPIO_Write(GPIOA, ~0x0008);
		Delay_ms(50);
		GPIO_Write(GPIOA, ~0x00010);
		Delay_ms(50);
		GPIO_Write(GPIOA, ~0x00020);
		Delay_ms(50);
		GPIO_SetBits(GPIOA,GPIO_Pin_All);
	}
}
