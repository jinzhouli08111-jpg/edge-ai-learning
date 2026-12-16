#include "stm32f10x.h"
#include "ir.h"

void Ir_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(IR_GPIO_CLK, ENABLE);

	GPIO_InitStructure.GPIO_Pin = IR_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;		/* 上拉输入 */
	GPIO_Init(IR_GPIO, &GPIO_InitStructure);
}

uint8_t Ir_Detected(void)
{
	/* 低电平有效：读到低电平说明检测到遮挡 */
	return (GPIO_ReadInputDataBit(IR_GPIO, IR_GPIO_PIN) == 0) ? 1 : 0;

}
