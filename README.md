# Zirconia Oxygen Analyzer

基于 STM32F411 的氧化锆氧浓度分析仪

## 项目简介

本项目基于 STM32F411 和 FreeRTOS 开发，实现氧化锆氧传感器的完整信号采集与处理链路。通过 ADS1115 高精度 ADC 采集传感器信号，基于能斯特方程计算氧浓度，支持 Modbus RTU 上位机通信、OLED 实时显示以及 PLC 标准模拟信号输出。

## 功能特性

| 功能模块 | 状态 | 说明 |
|---------|:----:|------|
| ADS1115 ADC 采样 | ✅ | I2C 通信，支持可编程增益 (PGA) |
| 氧化锆传感器信号采集 | ✅ | 原始数据 + 电压转换，消息队列分发 |
| 数字滤波处理 | ✅ | 滑动平均 + 一阶惯性滤波，抑制采样噪声 |
| Modbus RTU 通信 | ✅ | USART1，DMA 收发，保持寄存器读写 |
| OLED 显示 | ✅ | I2C2 驱动，实时显示 RAW 值和电压 |
| 氧浓度计算 | ✅ | 基于能斯特方程，温度补偿 |
| 探头温度检测 | ✅ | NTC 热敏电阻 + ADC 采集 |
| PID 温度控制 | ✅ | PWM 输出加热控制 |
| PLC 模拟量输出 | ✅ | TLC5615 DAC，氧浓度信号输出 |

## 系统架构

```
┌──────────────────────────────────────────────────────────────────────┐
│                        FreeRTOS Tasks                                │
├─────────────┬─────────────┬─────────────┬────────────┬──────────────┤
│  ZRO2 ADC   │  Modbus RTU │ OLED Display│  PID Temp  │ PLC Output   │
│  采集任务    │  通信任务    │  显示任务    │  控制任务   │  输出任务     │
│  (100ms)    │  (100ms)    │  (10ms)     │  (100ms)   │  (100ms)     │
└──────┬──────┴──────┬──────┴──────┬──────┴──────┬─────┴──────┬───────┘
       │             │             │             │            │
  ┌────▼────┐   ┌────▼────┐   ┌───▼───┐   ┌────▼────┐  ┌────▼────┐
  │ ADS1115 │   │ Modbus  │   │ OLED  │   │  PWM    │  │ TLC5615 │
  │  (I2C1) │   │ (USART1)│   │(I2C2) │   │ (PA6)   │  │  (SPI1) │
  └────┬────┘   └─────────┘   └───────┘   └─────────┘  └─────────┘
       │
  ┌────▼────────────────────┐
  │     数字滤波处理          │
  │  - 滑动平均滤波 (8点)    │
  │  - 一阶惯性滤波 (α=0.2) │
  └────┬────────────────────┘
       │
  ┌────▼────────────────────┐
  │  氧浓度计算 (能斯特方程) │
  │  + 消息队列 (3路分发)    │
  │  - OledQueue            │
  │  - MbQueue              │
  │  - PlcQueue             │
  └─────────────────────────┘
```

## 硬件平台

- **开发板**: 正点原子 STM32F411 Nano 系列
- **MCU**: STM32F411RCT6 (LQFP64)
- **系统时钟**: 100 MHz (HSE 8MHz + PLL)

### 外设资源

| 外设 | 用途 | 引脚 |
|------|------|------|
| I2C1 | ADS1115 ADC 通信、OLED 显示器 | PB6(SCL), PB7(SDA) |
| I2C2 | EEPROM | PB10(SCL), PB9(SDA) |
| USART1 | Modbus RTU (DMA) | PA9(TX), PA10(RX) |
| SPI1 | TLC5615 DAC | PA5(SCK), PA7(MOSI) |
| TIM3 CH1 | PWM 温度控制 | PA6 |
| ADC1 CH1 | NTC 温度采集 | PA1 |
| ADC1 CH9 | 电位器模拟输入 | PB1 |
| GPIO | LED 指示灯 x4 | PC0-PC3 |

## 软件环境

| 工具 | 版本 |
|------|------|
| STM32CubeMX | 6.17.0 |
| CMake | ≥ 3.22 |
| Ninja | 1.12.1 |
| arm-none-eabi-gcc | 15.2.1 |
| OpenOCD | 0.12.0 |

## 构建

```bash
# 配置 (Debug 模式)
cmake --preset Debug

# 编译
cmake --build build/Debug
```

构建产物: `build/Debug/ZrO2_Analyzer.elf`

支持预设:
- `Debug`: `-O0 -g3` (调试优化)
- `Release`: `-Os` (体积优化)

## 烧录与调试

使用 CMSIS-DAP 调试器，通过 OpenOCD 进行烧录和调试。VSCode 调试配置见 `.vscode/launch.json`。

## 项目结构

```
Zirconia-Oxygen-Analyzer/
├── App/
│   ├── Inc/              # 应用层头文件
│   │   ├── ads1115.h     # ADS1115 ADC 驱动
│   │   ├── digital_filter.h # 数字滤波算法
│   │   ├── mb_app.h      # Modbus 应用层
│   │   ├── o2_calc.h     # 氧浓度计算 (能斯特方程)
│   │   ├── oled_display_app.h
│   │   ├── pid.h         # PID 控制器
│   │   ├── plc_output_app.h
│   │   ├── sensor_zro2_app.h
│   │   ├── thermocouple.h # 温度采集
│   │   └── user_app.h    # 任务优先级定义
│   └── Src/              # 应用层源文件
├── Core/                 # CubeMX 生成代码 (勿手动修改)
├── Drivers/              # STM32 HAL & CMSIS
├── lib/
│   ├── modbus/           # FreeModbus RTU 库
│   └── oled/             # OLED 驱动库
├── Middlewares/          # FreeRTOS 内核
├── Docs/                 # 硬件文档、引脚分配
├── cmake/                # 工具链配置
├── CMakeLists.txt
└── ZrO2_Analyzer.ioc     # CubeMX 工程文件
```

## 开发计划

- [x] ADS1115 ADC 采样驱动
- [x] Modbus RTU 上位机通信
- [x] OLED 显示模块
- [x] 氧浓度计算 (能斯特方程)
- [x] 探头温度检测
- [x] PID 温度控制
- [x] 滤波算法优化
- [x] PLC 模拟量输出 (TLC5615)
- [ ] 系统参数掉电保存

## 许可证

[MIT License](LICENSE) - Copyright (c) 2026 YitingBai
