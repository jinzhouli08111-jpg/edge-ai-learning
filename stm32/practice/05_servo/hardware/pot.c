#include "stm32f10x.h"
#include "pot.h"

void Pot_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	ADC_InitTypeDef ADC_InitStructure;

	RCC_APB2PeriphClockCmd(POT_GPIO_CLK | POT_ADC_CLK, ENABLE);

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);

	GPIO_InitStructure.GPIO_Pin = POT_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(POT_GPIO, &GPIO_InitStructure);

	ADC_DeInit(POT_ADC);

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;					
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;						/* 单通道 */
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;					/* 单次转换 */
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	/* 软件触发 */
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;				/* 右对齐 */
	ADC_InitStructure.ADC_NbrOfChannel = 1;
	ADC_Init(POT_ADC, &ADC_InitStructure);

	/* 规则通道：PA7 ，排第 1 个，采样时间取最长 */
	ADC_RegularChannelConfig(POT_ADC, POT_ADC_CHANNEL, 1, ADC_SampleTime_239Cycles5);

	ADC_Cmd(POT_ADC, ENABLE);

	/* 上电必须校准一次，否则读数有固定偏差 */
	ADC_ResetCalibration(POT_ADC);
	while(ADC_GetResetCalibrationStatus(POT_ADC));
	ADC_StartCalibration(POT_ADC);
	while (ADC_GetCalibrationStatus(POT_ADC));
}

uint16_t Pot_Read(void)
{
	ADC_SoftwareStartConvCmd(POT_ADC, ENABLE);				/* 启动一次 */

	while (!ADC_GetFlagStatus(POT_ADC, ADC_FLAG_EOC));		/* 等转换完成 */

	return ADC_GetConversionValue(POT_ADC);					/* 读数据 */
}
