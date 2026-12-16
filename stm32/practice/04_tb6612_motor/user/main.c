#include "stm32f10x.h"		// Device header
#include "Delay.h"
#include "motor.h"
#include "key.h"

/*0 停 / 200 低 / 400 中 / 600 高 */
#define MOTOR_NUM        4
static const uint16_t CurrentSpeed[MOTOR_NUM ] = {0, 200, 400, 600};

int main(void)
{
	uint8_t KeyNum;			/* 0 无，1 加档，2 减档 */
	uint8_t origin = 0;		/* 挡位存储记录 */

	Motor_Init();
	Key_Init();
	Motor_SetSpeed(CurrentSpeed[origin]);

	while (1)
	{
		KeyNum = Key_GetNum();

		if (KeyNum == 1)	/* 加档 */
		
		{
			if (origin < MOTOR_NUM  - 1)
			{	
				origin++;
			}
			Motor_SetSpeed(CurrentSpeed[origin]);
		}
		else if (KeyNum == 2)		/* 减档 */
		{
			if (origin > 0)
			{
				origin--;
			}
			Motor_SetSpeed(CurrentSpeed[origin]);
		}

		Delay_ms(10);
	}
}
