# 舵机项目 · 逐行批注

> 逐行注释是**学习期的脚手架**：用来逼自己说清每一行为什么存在。
> 交付给别人或开源时不会这么写——那时只写"为什么这么做"（设计决策），不写"这一行在干什么"。
> 两者都要会：现在写全，以后才敢删。

---

## 1. `hardware/pot.h`

```c
#ifndef __POT_H                                             // 防止头文件被重复包含：同一 .c 里 include 两次也不会重复定义
#define __POT_H                                             // 与上面的 #ifndef 配对：第一次包含时把标记立起来

#include "stm32f10x.h"                                      // 引入标准库的类型与寄存器定义（GPIOA、ADC1 这些名字都来自这里）

#define POT_ADC             ADC1                            // 指定用哪个 ADC：F103 有 ADC1/2/3，本板电位器接在 ADC1
#define POT_ADC_CLK         RCC_APB2Periph_ADC1             // ADC1 挂在 APB2 总线，开时钟必须用这个宏名
#define POT_ADC_CHANNEL     ADC_Channel_7                   // 采样通道 7：PA7 在芯片内部固定连到 ADC1_IN7，不是随便选的
#define POT_GPIO            GPIOA                           // 引脚所属端口
#define POT_GPIO_CLK        RCC_APB2Periph_GPIOA            // GPIOA 也挂 APB2，要单独开时钟
#define POT_GPIO_PIN        GPIO_Pin_7                      // 具体第 7 脚

void Pot_Init(void);                                        // 声明初始化：配置 PA7 与 ADC1，调用后才能读
uint16_t Pot_Read(void);                                    // 声明读一次：返回 0~4095

#endif                                                      // 头文件保护结束
```

---

## 2. `hardware/pot.c`

```c
#include "stm32f10x.h"                                      // 引入寄存器地址、位定义、类型
#include "pot.h"                                            // 引入本模块的宏，保证 .c 与 .h 用的是同一套名字

void Pot_Init(void)                                         // 初始化：把 PA7 配成模拟输入、把 ADC1 配成"按需读一次"
{
	GPIO_InitTypeDef GPIO_InitStructure;                    // 声明 GPIO 配置结构体（局部变量，初始化完就不用了）
	ADC_InitTypeDef ADC_InitStructure;                      // 声明 ADC 配置结构体

	RCC_APB2PeriphClockCmd(POT_GPIO_CLK | POT_ADC_CLK, ENABLE);   // 一次调用开两个时钟：不供时钟，后面所有寄存器写入都无效
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);                       // ADC 时钟 = 72MHz/6 = 12MHz；超过 14MHz 读数会飘

	GPIO_InitStructure.GPIO_Pin = POT_GPIO_PIN;             // 选定 PA7 这一根脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;           // 模拟输入：引脚直连 ADC 采样电容，绕开数字输入电路
	GPIO_Init(POT_GPIO, &GPIO_InitStructure);               // 把这两项写进 GPIOA 寄存器，配置即刻生效

	ADC_DeInit(POT_ADC);                                    // 先把 ADC1 复位成出厂默认；否则上次残留的"连续转换"等配置会带过来

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;      // 独立模式：只用 ADC1，不和 ADC2 组成双 ADC 同步
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;           // 关闭扫描：只采一个通道，不需要按序列轮转
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;     // 关闭连续转换：采一次就停，等下一条启动命令
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  // 不用外部触发：由软件命令启动转换
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;  // 结果右对齐：DR 低 12 位就是 0~4095，可直接当整数用
	ADC_InitStructure.ADC_NbrOfChannel = 1;                 // 序列长度 1：与"关闭扫描"必须一致，否则行为不一致
	ADC_Init(POT_ADC, &ADC_InitStructure);                  // 六项一次性写进 ADC1 的配置寄存器

	ADC_RegularChannelConfig(POT_ADC, POT_ADC_CHANNEL, 1, ADC_SampleTime_239Cycles5);  // 通道7排第1位 + 采样时间最长：电位器是高阻源，采样电容需要时间充满

	ADC_Cmd(POT_ADC, ENABLE);                               // 给 ADC1 上电：前面都只是配置，这一句才真正启动外设

	ADC_ResetCalibration(POT_ADC);                          // 启动"复位校准"：清掉上一次的校准数据
	while(ADC_GetResetCalibrationStatus(POT_ADC));          // 等复位校准完成：等的是内部状态位，很快返回
	ADC_StartCalibration(POT_ADC);                          // 启动正式校准：测出内部电容误差并补偿
	while (ADC_GetCalibrationStatus(POT_ADC));               // 等校准完成：不做这一步，读数会有几十码的固定偏差
}

uint16_t Pot_Read(void)                                     // 读一次：启动转换 → 等结束 → 取结果
{
	ADC_SoftwareStartConvCmd(POT_ADC, ENABLE);              // 软件方式启动一次转换（对应上面"软件触发"的配置）

	while (!ADC_GetFlagStatus(POT_ADC, ADC_FLAG_EOC));      // 死等 EOC（转换结束）标志；❌ 无超时，ADC 配错会永久卡死

	return ADC_GetConversionValue(POT_ADC);                 // 读数据寄存器：这次读会自动清 EOC，不用手动清
}
```

---

## 3. `hardware/servo.h`

```c
#ifndef __SERVO_H                                           // 防止重复包含
#define __SERVO_H                                           // 立起标记

#include "stm32f10x.h"                                      // 需要 TIM_TypeDef、RCC 时钟宏等定义

#define SERVO_TIM          TIM3                             // 用 TIM3 出 PWM：TIM2~4 各有 4 个通道，够用
#define SERVO_TIM_CLK      RCC_APB1Periph_TIM3              // TIM3 挂 APB1（低速总线），开时钟用它
#define SERVO_GPIO         GPIOA                            // PWM 从 GPIOA 输出
#define SERVO_GPIO_CLK     RCC_APB2Periph_GPIOA             // GPIOA 挂 APB2，独立开时钟
#define SERVO_PIN          GPIO_Pin_6                       // PA6 = TIM3_CH1：引脚与通道在芯片内部固定绑定
#define SERVO_PSC          (72 - 1)                         // 分频 = 72 → 计数频率 1MHz → 1 个计数正好 1µs

#define SERVO_PERIOD_US    20000                            // 周期 20000 个计数 = 20ms = 50Hz，舵机标准刷新率
#define SERVO_MIN_US       500                              // 0° 的脉宽（µs）：再小会顶上机械限位
#define SERVO_MAX_US       2500                             // 180° 的脉宽（µs）
#define SERVO_ANGLE_MAX    180                              // 角度上限，用于限幅

void Servo_Init(void);                                      // 初始化 PWM，并把舵机放到确定位置
void Servo_SetPulse(uint16_t us);                           // 直接给脉宽（µs），驱动层内部限幅
void Servo_SetAngle(uint16_t angle);                        // 给角度（0~180）；当前实现错误，见 servo.c 批注

#endif                                                      // 保护结束
```

---

## 4. `hardware/servo.c`

```c
#include "stm32f10x.h"                                      // 寄存器与类型定义
#include "servo.h"                                          // 本模块的宏与声明

void Servo_Init(void)                                       // 初始化：配好 TIM3_CH1 的 50Hz PWM
{
	GPIO_InitTypeDef GPIO_InitStructure;                    // GPIO 配置结构体
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;          // 定时器时基配置（分频、周期、计数方向）
	TIM_OCInitTypeDef TIM_OCInitStructure;                  // 输出比较（PWM）配置

	RCC_APB1PeriphClockCmd(SERVO_TIM_CLK, ENABLE);          // 开 TIM3 时钟（APB1）
	RCC_APB2PeriphClockCmd(SERVO_GPIO_CLK, ENABLE);         // 开 GPIOA 时钟（APB2）

	GPIO_InitStructure.GPIO_Pin = SERVO_PIN;                // 选定 PA6
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;         // 复用推挽：定时器要接管这个脚，普通推挽出不来波形
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;       // 50MHz 翻转速度，PWM 边沿才够陡
	GPIO_Init(SERVO_GPIO, &GPIO_InitStructure);             // 写入寄存器，引脚交给定时器

	TIM_TimeBaseStructure.TIM_Prescaler = SERVO_PSC;        // 预分频 72-1：让计数频率变成 1MHz（1 计数 = 1µs）
	TIM_TimeBaseStructure.TIM_Period = SERVO_PERIOD_US - 1; // ARR = 19999：0~19999 共 20000 个数 = 20ms；写 20000 会变成 20.001ms
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // 死区/滤波时钟不分频：这里没用到，保持默认
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  // 向上计数：从 0 数到 ARR
	TIM_TimeBaseInit(SERVO_TIM, &TIM_TimeBaseStructure);    // 写入时基配置

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;       // PWM1 模式：计数值 < CCR 时输出高电平
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;  // 使能该通道输出，否则只是内部比较不算输出
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;      // 有效电平为高：脉宽就是高电平持续的时间
	TIM_OCInitStructure.TIM_Pulse = SERVO_MIN_US;           // 初始 CCR = 500 → 上电先给 0°（注释写"初始0"指的是角度）
	TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);           // 写入通道 1（对应 PA6）

	TIM_OC1PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);  // CCR 用影子寄存器：新值等本周期结束才生效，避免输出半截脉冲
	TIM_ARRPreloadConfig(SERVO_TIM, ENABLE);                // ARR 也用影子寄存器：改周期时不产生畸形周期
	TIM_Cmd(SERVO_TIM, ENABLE);                             // 启动定时器，PA6 立刻开始出 50Hz 方波

	Servo_SetPulse(SERVO_MIN_US);                           // 明确把舵机放到 0°：上电位置是确定的，不继承上次断电状态
}

void Servo_SetPulse(uint16_t us)                            // 给脉宽（µs），内部限幅后写 CCR
{
	if (us < SERVO_MIN_US)                                  // 低于 500µs：舵机会顶机械限位、堵转发热
	{
		us = SERVO_MIN_US;                                  // 夹到下限
	}
	if (us > SERVO_MAX_US)                                  // 高于 2500µs：同样会顶限位
	{
		us = SERVO_MAX_US;                                  // 夹到上限
	}

	TIM_SetCompare1(SERVO_TIM, us);                         // 写 CCR1：因为是 1MHz 计数，µs 数值可以直接当计数值用
}

void Servo_SetAngle(uint16_t angle)                         // 给角度（0~180），期望内部转成脉宽
{
	if (angle > SERVO_ANGLE_MAX)                            // 角度超过 180 就限到 180
	{
		angle = SERVO_ANGLE_MAX;
	}

	Servo_SetPulse(angle);                                  // ❌ 错误：把"角度"当"微秒"传了。0/90/180 都会被下面限幅成 500µs，舵机永远不动
}
```

---

## 5. `user/main.c`

```c
#include "stm32f10x.h"                                      // 寄存器与类型定义
#include "Delay.h"                                          // Delay_ms / Delay_us
#include "servo.h"                                          // 舵机接口
#include "pot.h"                                            // 电位器（ADC）接口

#define POT_ADC_MIN        0                                // ADC 下限：电位器转到最左
#define POT_ADC_MAX        4095                             // ADC 上限：12 位满量程
#define SERVO_DEADBAND_US  10                               // 死区 10µs：变化小于它就不重写，压噪声防抖

uint16_t Pot_ToPulse(uint16_t adc)                          // 把 0~4095 线性映射成 500~2500µs
{
	uint32_t v = adc;                                       // 用 32 位承接：后面 v*2000 最大 819 万，16 位装不下会溢出

	if (v < POT_ADC_MIN) v = POT_ADC_MIN;                   // ⚠️ 恒假：v 无符号不可能 < 0，编译器会报 always false
	if (v > POT_ADC_MAX) v = POT_ADC_MAX;                   // 上限保护：万一读到越界值也不算飞

	return (uint16_t)(SERVO_MIN_US + (v - POT_ADC_MIN) * (SERVO_MAX_US - SERVO_MIN_US) / (POT_ADC_MAX - POT_ADC_MIN));  // 先乘后除（顺序反了会被整除抹成 0），结果 500~2500µs
}

int main(void)                                              // 主函数：上电后进入死循环，持续"采样→滤波→映射→输出"
{
	int32_t filter;                                         // 滤波后的 ADC 值（用有符号：diff 可能为负）
	int32_t diff;                                           // 本次采样与滤波值的差，即"误差"
	uint16_t last_pulse = 0;                                // 上次真正写出去的脉宽；初值 0 保证第一拍一定写
	uint16_t pulse;                                         // 本拍算出来的目标脉宽

	Servo_Init();                                           // 先初始化执行器：万一后面卡住，舵机已停在确定位置
	Pot_Init();                                             // 再初始化传感器

	filter = Pot_Read();                                    // 用真实值初始化滤波器，避免从 0 爬升导致上电猛甩

	while (1)                                               // 死循环：裸机程序的主体
	{
		diff = Pot_Read() - filter;                         // 读新采样，算与当前滤波值的差
		filter += diff / 8;                                 // 一阶 IIR 低通（α=1/8）：每次只往目标挪 1/8，噪声被摊平

		pulse = Pot_ToPulse((uint16_t)filter);              // 把滤波后的 ADC 值映射成脉宽

		if (pulse > last_pulse + SERVO_DEADBAND_US || pulse < last_pulse - SERVO_DEADBAND_US)  // 只有变化超过 10µs 才动手
		{
			Servo_SetPulse(pulse);                          // 写 CCR，舵机开始转
			last_pulse = pulse;                             // 记住这次写出去的值，供下一拍比较
		}

		Delay_ms(20);                                       // 一拍 20ms → 采样率 50Hz；换成 DMA 后这一行会消失
	}
}
```

---

## 6. 五个必须记住的点

| # | 点 | 在哪 |
|---|---|---|
| 1 | ARR 要写 `周期 - 1`（19999，不是 20000） | `servo.c` 时基配置 |
| 2 | 中间结果用 `uint32_t` 承接，否则 4095×2000 溢出 | `main.c` 的 `Pot_ToPulse` |
| 3 | 先乘后除，顺序反了会被整除抹成 0 | `main.c` 的映射公式 |
| 4 | 所有 `while` 等硬件标志都要有超时 | `pot.c` 的 `Pot_Read`（缺）vs `ultrasonic.c`（有） |
| 5 | 限幅会掩盖类型错误——错的东西可能"看起来正常运行" | `servo.c` 的 `Servo_SetAngle` |
