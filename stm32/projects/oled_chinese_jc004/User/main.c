#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

extern const uint8_t BMP_ICON[];

int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	while (1)
	{	
		OLED_ShowCN(1,1,0,1);
		OLED_ShowCN(1,2,1,1);
		OLED_ShowCN(1,3,2,1);
		OLED_ShowCN(1,4,3,1);
		OLED_ShowCN(1,5,4,1);
		OLED_ShowCN(1,6,5,1);
		OLED_ShowCN(1,7,6,1);
		OLED_ShowCN(1,8,7,1);
		OLED_ShowCN(2,1,8,1);
		OLED_ShowCN(2,2,9,1);
		OLED_ShowCN(2,3,10,1);
		OLED_ShowCN(2,4,11,1);
		OLED_ShowCN(2,5,12,1);
		OLED_ShowCN(2,6,13,1);

	}
}



