# 实际CubeMX配置

芯片：STM32F411RCT6 | 外部晶振：8MHz | 主频：100MHz

## 引脚

> ads1115, oled-display
- PB9:  I2C2_SDA
- PB10: I2C2_SCL

> modbus, debug_urat
- PA10: USART1_RX
- PA9:  USART1_TX

/*----------------- 丁飞 -----------------*/

<!-- > 热电偶温度测量
- PA0:  ADC1_CH0  /// NTC 热敏电阻冷端模拟输入
- PA1:  ADC1_CH1  /// 热电偶电压模拟输入 -->

> PWM 输出
- PA6:  TIM3_CH1 PWM  /// 加热器 PWM 输出

/*----------------- 胡佳 -----------------*/

> 热电偶温度测量
- PA1:  ADC1_IN1  /// 冷端测温
- PB1:  ADC1_IN9  /// 热端测温

> EEPROM
- PB6:  I2C1_SCL
- PB7:  I2C1_SDA

> tlc5615
- PA4:  DAC_CS
- PA5:  SPI1_SCK
- PA7:  SPI1_MOSI

## TIM

### TIM4
> modbus 帧检测

由 `lib/modbus/port/porttimer.c` 定义，而不是通过 CubeMX 配置。

### TIM3
> PWM 输出

## 使用中断资源

USART1, I2C2_EV/ER, TIM4, SysTick + FreeRTOS 异常

## USART1

| 配置项 | 设置值 |
|--------|--------|
| Mode | **Asynchronous** |
| Baud Rate | **115200** |
| Word Length | 8 Bits |
| Parity | None |
| Stop Bits | 1 |
| Hardware Flow Control | Disable |

**DMA Settings（推荐）：**
- Add → USART1_RX（Mode: Circular, Data Width: Byte）
- Add → USART1_TX（Mode: Normal, Data Width: Byte）

**NVIC Settings：**
- 勾选 USART1 global interrupt

## FreeRTOS

**General Settings：**

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Interface | **CMSIS_V2** | 推荐CMSIS-RTOS V2 API |
| Heap Size | **0x2000** (8KB) | 任务栈+动态分配 |
| Timer Task Priority | **osPriorityNormal** | |
| Timer Task Stack Size | **256** words (1KB) | |