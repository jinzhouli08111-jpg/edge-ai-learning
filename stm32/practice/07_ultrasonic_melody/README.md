# 07 超声波小琴

- 来源：电协笔试练习 7
- 主控：STM32F103C8T6
- Keil 工程：`Project.uvprojx`

## 功能

TIM2 测量超声波回波宽度，根据距离通过 TIM3 PWM 驱动蜂鸣器演奏不同音调。

## 目录

- `user/` 或 `User/`：主程序与中断文件
- `hardware/` 或 `Hardware/`：外设驱动
- `library/`、`start/`、`system/`：STM32F10x 标准外设库与启动文件
- `Project.uvprojx`：Keil uVision5 工程文件

编译产物（`Objects/`、`Listings/` 等）未纳入仓库。
