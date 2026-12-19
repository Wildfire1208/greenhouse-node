# 面向设施农业的主动自检环境监测节点

基于 STM32F103C8T6 + FreeRTOS，利用执行器施加已知激励，实现传感器在线自检。

## 硬件

| 模块 | 型号 | 接口 / 引脚 |
|---|---|---|
| 主控 | STM32F103C8T6（正点原子 BEE BLOCK） | — |
| 光敏传感器 | ATK-MB001 | ADC1_IN0 / PA0 |
| 雨量传感器 | ATK-MB009 | ADC1_IN1 / PA1 |
| 热敏传感器 | ATK-MB002 | ADC1_IN2 / PA2 |
| 土壤湿度传感器 | ATK-MB008 | ADC1_IN3 / PA3 |
| OLED | — | I2C2 / PB10 PB11 |
| SPI Flash | W25Q64 | SPI1 / PA4–PA7 |
| EEPROM | AT24C02 | I2C2 |
| 编码器 | ATK-MB013 (EC11) | PB6 PB7 |
| 加热电阻 | 22Ω 2W | PA8 经 S8050 驱动 |
| 补光 LED | 5mm 白光 | 经 S8050 驱动 |

## 传感器标定（实测）

| 通道 | 传感器 | 状态 A | raw | 状态 B | raw | 关系 |
|---|---|---|---|---|---|---|
| 0 | 光敏 | 强光 | 800 | 全遮 | 4080 | 负相关 |
| 1 | 雨量 | 干燥 | 25 | 淋水 | 1700 | 正相关 |
| 2 | 热敏 | 室温 | 2970 | 烘烤 | 1650 | 负相关 |
| 3 | 土壤湿度 | 干燥 | 9 | 湿透 | 1900 | 正相关 |

原始数据见 `docs/传感器标定表.xlsx`。

## 技术栈

C / STM32 HAL / ADC+DMA / I2C / SPI / UART / FreeRTOS

## 目录

- `01_app/` — 应用层
- `02_bsp/` — 板级支持（驱动）
- `03_utils/` — 工具
- `docs/` — 文档与数据
- `notes/` — 调试笔记

> 课程设计项目 | 2026.12

## 固件源码

Keil 工程位于本机 `D:\虚拟c盘\串口发送`（正点原子 HAL 工程框架，工程文件 `Projects/MDK-ARM/atk_f103.uvprojx`）。
本仓库中的源码是同步副本：

| 仓库路径 | Keil 工程路径 | 说明 |
|---|---|---|
| `01_app/main.c` | `Users/main.c` | 主程序 |
| `02_bsp/adc_dma.c` | `Users/adc_dma.c` | ADC1 四通道 + DMA 驱动 |
| `02_bsp/adc_dma.h` | `Users/adc_dma.h` | 头文件 |

> 修改后需手动同步两处（或后续把整个 Keil 工程移入仓库）。
