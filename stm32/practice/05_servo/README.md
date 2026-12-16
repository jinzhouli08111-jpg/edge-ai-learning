# 05 舵机 + ADC 采样

- 来源：电协笔试练习 5
- 主控：STM32F103C8T6
- Keil 工程：`Project.uvprojx`

## 功能

ADC 读取电位器，经一阶低通与死区处理后输出 PWM 控制舵机；工程结构包含标准外设库。

## 目录

- `user/` 或 `User/`：主程序与中断文件
- `hardware/` 或 `Hardware/`：外设驱动
- `library/`、`start/`、`system/`：STM32F10x 标准外设库与启动文件
- `Project.uvprojx`：Keil uVision5 工程文件

编译产物（`Objects/`、`Listings/` 等）未纳入仓库。
