#include "stm32f10x.h"		// Device header
#include "Delay.h"
#include "servo.h"
#include "pot.h"

#define POT_ADC_MIN        0        /* 电位器转到最小时的 ADC */
#define POT_ADC_MAX        4095     /* 电位器转到最大时的 ADC */
#define SERVO_DEADBAND_US  10       /* 变化太小就不写，防抖动 */

uint16_t Pot_ToPulse(uint16_t adc)
{
	uint32_t v = adc;

	if (v < POT_ADC_MIN) v = POT_ADC_MIN;		/* 先限幅，避免无符号*/
	if (v > POT_ADC_MAX) v = POT_ADC_MAX;

	return (uint16_t)(SERVO_MIN_US +(v - POT_ADC_MIN) * (SERVO_MAX_US - SERVO_MIN_US) /(POT_ADC_MAX - POT_ADC_MIN));
}	/*当前脉宽*/

int main(void)
{
	int32_t filter;					/* 滤波后的电位器值 */
	int32_t diff;					
	uint16_t last_pulse = 0;		/* 上次写出的脉宽,第一次执行必成立 */
	uint16_t pulse;

	Servo_Init();
	Pot_Init();

	filter = Pot_Read();
	while (1)
	{
		diff = Pot_Read() - filter;		/* 采样 + 低通滤波 */
		filter += diff / 8;

		pulse = Pot_ToPulse((uint16_t)filter);		/* 映射成脉宽 */

		if (pulse > last_pulse + SERVO_DEADBAND_US ||pulse < last_pulse - SERVO_DEADBAND_US)/* 超过限度才更新，否则忽略此脉宽的细微变化*/
		{
			Servo_SetPulse(pulse);
			last_pulse = pulse;
		}

		Delay_ms(20);
	}
}
