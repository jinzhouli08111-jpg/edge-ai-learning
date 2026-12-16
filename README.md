# edge-ai-learning

电子信息 / 算法与信息处理 / 端侧 AI 推理优化 · 学习与项目记录

深圳大学 · 2026 级 · 电子信息工程

## 目标

- 打磨 C 语言地基（指针 / 内存 / 位操作）
- 用 WSL2 + gcc + Makefile 走通 Linux 下的 C 开发流程
- 每个项目 README 都写清三个数字：耗时、内存占用、误差

## 工程索引

| 目录 | 内容 | 状态 |
| --- | --- | --- |
| `01-hello` | hello world + Makefile，环境自检 | ✅ |
| `stm32/practice` | 电协笔试 7 个 STM32 练习工程 | ✅ |
| `stm32/projects` | 6 个自选 STM32 练习工程 | ✅ |
| `docs` | 舵机项目逐行批注与 PWM/TIM 笔记 | ✅ |

## 环境

- Windows 11 + WSL2 (Ubuntu 22.04)
- gcc 11.4 / GNU Make 4.3 / gdb / git 2.34.1
- 编译一律在 WSL 的 `~/` 下进行，不在 `/mnt/c`、`/mnt/d` 里 make
- STM32 工程使用 Keil uVision5 / MDK-ARM，主控 STM32F103C8T6，标准外设库

## 常用命令

```bash
cd ~/edge-ai-learning/01-hello
make          # 编译
./hello       # 运行
make clean    # 清理
```

## STM32 工程（13 个）

### 电协笔试练习（`stm32/practice/`）

| 项目 | 目录 | 说明 |
|---|---|---|
| 01 三色 LED | `stm32/practice/01_three_color_led` | 三色 LED 点亮练习，理解 GPIO 输出控制。 |
| 02 LED 流水灯（练习） | `stm32/practice/02_led_chaser` | 使用延时循环实现 LED 流水灯。 |
| 03 OLED 显示中文 | `stm32/practice/03_oled_chinese` | 通过 OLED 驱动显示中文点阵与字符串。 |
| 04 TB6612 电机驱动 | `stm32/practice/04_tb6612_motor` | 使用 TB6612 驱动模块控制直流电机。 |
| 05 舵机 + ADC 采样 | `stm32/practice/05_servo` | ADC 读取电位器，经一阶低通与死区处理后输出 PWM 控制舵机。 |
| 06 红外避障 | `stm32/practice/06_ir_obstacle` | 红外传感器检测与报警，包含连续采样防抖逻辑。 |
| 07 超声波小琴 | `stm32/practice/07_ultrasonic_melody` | TIM2 测量超声波回波宽度，根据距离通过 TIM3 PWM 驱动蜂鸣器演奏音调。 |

### 自选练习（`stm32/projects/`）

| 项目 | 目录 | 说明 |
|---|---|---|
| LED 流水灯（v2） | `stm32/projects/led_chaser_v2` | LED 流水灯练习。 |
| LED 流水灯 | `stm32/projects/led_chaser` | LED 流水灯基础练习。 |
| LED 闪烁 | `stm32/projects/led_blink` | 最基础的 LED 闪烁程序。 |
| 光敏传感器控制蜂鸣器 | `stm32/projects/light_sensor_buzzer` | 读取光敏传感器数字输入控制蜂鸣器。 |
| 蜂鸣器 | `stm32/projects/buzzer` | 蜂鸣器驱动基础练习。 |
| JC004 OLED 显示中文 | `stm32/projects/oled_chinese_jc004` | JC004 OLED 模块中文显示练习。 |

### 工程说明

- 打开对应目录下的 `Project.uvprojx` 或 `project.uvprojx` 即可编译
- 仓库只保留源码、外设库与 Keil 工程文件；`Objects/`、`Listings/`、`DebugConfig/`、`*.uvguix.*` 与演示视频已清理
- 相关笔记：
  - [舵机项目逐行批注](docs/servo_line_by_line.md)
  - [servo PWM/TIM 笔记](docs/servo_pwm_tim_notes.md)

这些项目属于嵌入式入门与 STM32 外设练习，代码以学习记录为主，尚未做量产级验证。后续会继续补充 ADC + DMA 采样前端、定点滤波和端侧模型部署相关的工程。
