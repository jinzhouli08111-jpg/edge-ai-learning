#include "stm32f10x.h"		// Device header
#include "Delay.h"
#include "ultrasonic.h"
#include "buzzer.h"

#define DIST_MIN_CM         2
#define DIST_MAX_CM         40

#define SEG_NUM             7
static const uint8_t SegUpper[SEG_NUM] = {7, 12, 17, 23, 29, 35, 40};

#define NOTE_DO             262
#define NOTE_RE             294
#define NOTE_MI             330
#define NOTE_FA             349
#define NOTE_SOL            392
#define NOTE_LA             440
#define NOTE_SI             494


/* 近端 = Si，远端 = Do */
static const uint16_t SegNote[SEG_NUM] = {NOTE_SI, NOTE_LA, NOTE_SOL, NOTE_FA,
                                          NOTE_MI, NOTE_RE, NOTE_DO};


 /* 超声波每测一次要等回波消失，否则上一次的余波会被当成回波，读出来的距离是错的 */
#define MEASURE_MS          60

int main(void)
{
	uint16_t dist;				/* 本次测到的距离，0 = 没测到 */
	uint16_t note = 0;			/* 本次应该发的音，0 = 静音 */
	uint16_t last_note = 0;		/* 上次发的音，用来判断要不要改 */
	uint8_t i;

	Buzzer_Init();				/* 初始静音 */
	Ultrasonic_Init();

	while (1)
	{
		dist = Ultrasonic_GetDistance();

		if (dist < DIST_MIN_CM || dist > DIST_MAX_CM)
		{
			note = 0;						/* 超出 2~40范围，静音，dist = 0没测到，也走这里） */
		}
		else
		{
			/* 从上界最小的区间开始比，第一个装得下的就是它所在的区间 */
			for (i = 0; i < SEG_NUM; i++)
			{
				if (dist <= SegUpper[i])
				{
					note = SegNote[i];
					break;
				}
			}
		}

		/*只在音调变化时才改 PWM 每60ms都写一次边界上会出现异响，记下上次的音，变了才更新，声音干净 */
		if (note != last_note)
		{
			if (note == 0)
			{
				Buzzer_Off();				/* 静音 */
			}
			else
			{
				Buzzer_SetFreq(note);		/* 发这个音 */
			}
			last_note = note;
		}

		Delay_ms(MEASURE_MS);
	}
}
