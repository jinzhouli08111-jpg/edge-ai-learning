#include "stm32f10x.h"		// Device header
#include "Delay.h"
#include "ir.h"
#include "buzzer.h"
#include "led.h"

#define TICK_MS             10
/*0 = 红灯闪 + 蜂鸣器间断响
1 = 红灯常亮 + 蜂鸣器长鸣 */
#define ALARM_STEADY        1

/* 节奏：响(亮) 150ms -停500ms -循环 */
#define BEEP_ON_MS          150
#define BEEP_OFF_MS         500

#define DEBOUNCE_TICKS      3 /*防抖*/

int main(void)
{
	uint8_t det_now;				/* 本拍读到的遮挡状态 */
	uint8_t det_stable = 0;			/* 防抖后的稳定状态 */
	uint8_t det_prev = 0;			/* 上一拍的稳定状态*/
	uint8_t debounce = 0;		/* 防抖计数 */
	uint8_t alarm_on = 0;			/* 报警输出状态 */
	uint16_t tick = 0;				/* 报警节奏计时(ms) */

	Buzzer_Init();					/* 初始静音 */
	Led_Init();						/* 初始灯灭 */
	Ir_Init();						/* 上拉输入 */

	while (1)
	{
		det_now = Ir_Detected();

		if (det_now == det_stable)
		{
			debounce = 0;						/* 和上次一样，不用动 */
		}
		else if (++debounce >= DEBOUNCE_TICKS)	/* 连续几拍都变过来了 */
		{
			det_stable = det_now;					/* 接受新状态 */
			debounce = 0;
		}

		if (det_stable == 0)
		{
			/* 无遮挡：绿灯常亮、红灯灭、蜂鸣器静音 */
			alarm_on = 0;
			tick = 0;
			Buzzer_Ctrl(0);
			Led_Red_Ctrl(0);
			Led_Green_Ctrl(1);
		}
		else
		{
			/* 有遮挡：绿灯灭，红灯与蜂鸣器同步报警 */
			Led_Green_Ctrl(0);

			if (det_prev == 0)			/* 刚进入报警：立刻先响一声*/
			{
				alarm_on = 1;
				tick = 0;
				Buzzer_Ctrl(1);
				Led_Red_Ctrl(1);
			}

#if ALARM_STEADY
			/* 1：红灯常亮 蜂鸣器长鸣 */
			Buzzer_Ctrl(1);
			Led_Red_Ctrl(1);
#else
			/* 2：红灯闪 蜂鸣器间断响（两者同步） */
			tick += TICK_MS;
			if (tick >= (alarm_on ? BEEP_ON_MS : BEEP_OFF_MS))
			{
				tick = 0;
				alarm_on = !alarm_on;
				Buzzer_Ctrl(alarm_on);				/* 响 / 停 */
				Led_Red_Ctrl(alarm_on);				/* 同时 亮 / 灭 */
			}
#endif
		}

		det_prev = det_stable;			/* 记住本拍状态，供下一拍判断"刚进入报警" */
		Delay_ms(TICK_MS);
	}
}
