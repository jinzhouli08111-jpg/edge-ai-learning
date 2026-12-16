# edge-ai-learning

深圳大学电子信息类 2026 级本科生的嵌入式与端侧 AI 学习仓库。

当前收录 **13 个 STM32F103 标准外设库 Keil MDK 工程**，分为：

- `stm32/practice/`：电协笔试 7 个练习
- `stm32/projects/`：其余 6 个 STM32 练习工程

## 项目一览

| 项目 | 目录 | 说明 |
|---|---|---|
| 01 三色 LED | `stm32/practice/01_three_color_led` | 三色 LED 点亮练习，理解 GPIO 输出控制。 |
| 02 LED 流水灯（练习） | `stm32/practice/02_led_chaser` | 使用延时循环实现 LED 流水灯。 |
| 03 OLED 显示中文 | `stm32/practice/03_oled_chinese` | 通过 OLED 驱动显示中文点阵与字符串。 |
| 04 TB6612 电机驱动 | `stm32/practice/04_tb6612_motor` | 使用 TB6612 驱动模块控制直流电机。 |
| 05 舵机 + ADC 采样 | `stm32/practice/05_servo` | ADC 读取电位器，经一阶低通与死区处理后输出 PWM 控制舵机；工程结构包含标准外设库。 |
| 06 红外避障 | `stm32/practice/06_ir_obstacle` | 红外传感器检测与报警，包含连续采样防抖逻辑。 |
| 07 超声波小琴 | `stm32/practice/07_ultrasonic_melody` | TIM2 测量超声波回波宽度，根据距离通过 TIM3 PWM 驱动蜂鸣器演奏不同音调。 |
| LED 流水灯（v2） | `stm32/projects/led_chaser_v2` | LED 流水灯练习，保留工程源码与 Keil 工程文件。 |
| LED 流水灯 | `stm32/projects/led_chaser` | LED 流水灯基础练习。 |
| LED 闪烁 | `stm32/projects/led_blink` | 最基础的 LED 闪烁程序。 |
| 光敏传感器控制蜂鸣器 | `stm32/projects/light_sensor_buzzer` | 读取光敏传感器数字输入控制蜂鸣器。 |
| 蜂鸣器 | `stm32/projects/buzzer` | 蜂鸣器驱动基础练习。 |
| JC004 OLED 显示中文 | `stm32/projects/oled_chinese_jc004` | JC004 OLED 模块中文显示练习，位于原始项目的嵌套目录中，已整理到工程根目录。 |

## 工程说明

- 主控：STM32F103C8T6
- 开发环境：Keil uVision5 / MDK-ARM
- 库：STM32F10x 标准外设库（`library/`、`start/`、`system/`）
- 打开对应目录下的 `Project.uvprojx` 或 `project.uvprojx` 即可编译

仓库中只保留源码、外设库与 Keil 工程文件；`Objects/`、`Listings/`、`DebugConfig/`、`*.uvguix.*` 与演示视频已从版本控制中清理。

## 相关笔记

- [舵机项目逐行批注](docs/servo_line_by_line.md)
- [servo PWM/TIM 笔记](docs/servo_pwm_tim_notes.md)

## 学习阶段说明

这些项目属于嵌入式入门与 STM32 外设练习，代码以学习记录为主，尚未做量产级验证。后续会继续补充 ADC + DMA 采样前端、定点滤波和端侧模型部署相关的工程。
