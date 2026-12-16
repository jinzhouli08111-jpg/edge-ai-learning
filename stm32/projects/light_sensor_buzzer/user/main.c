#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "buzzer.h"
#include "lightsensor.h"

int main(void)
{	
	Buzzer__Init();
	Lightsensor_Init();
	while(1)
	{
		if(LightSensor_Get() == 1)
		{
			Buzzer_ON();
		
		}
		else
		{
			Buzzer_OFF();
		
		}
	}
}
