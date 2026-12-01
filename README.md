# Zirconia Oxygen Analyzer

![CI](https://github.com/yitbai/Zirconia-Oxygen-Analyzer/actions/workflows/ci.yml/badge.svg)

基于 STM32F411 的氧化锆氧浓度分析仪

> 作者：Yiting Bai（GitHub [@yitbai](https://github.com/yitbai)，代码中的 `yitBai` 为同一人）

![OLED 实时显示 RAW / 电压 / 氧浓度](assets/oled.jpg)

## 项目简介

本项目基于 STM32F411 和 FreeRTOS 开发，实现氧化锆氧传感器的完整信号采集与处理链路。通过 ADS1115 高精度 ADC 采集传感器信号，基于能斯特方程计算氧浓度，支持 Modbus RTU 上位机通信、OLED 实时显示以及 PLC 标准模拟信号输出。

## 功能特性

| 功能模块 | 状态 | 说明 |
|---------|:----:|------|
| ADS1115 ADC 采样 | ✅ | I2C 通信，支持可编程增益 (PGA) |
| 氧化锆传感器信号采集 | ✅ | 原始数据 + 电压转换，消息队列分发 |
| 数字滤波处理 | ✅ | 滑动平均 + 一阶惯性滤波，抑制采样噪声 |
| Modbus RTU 通信 | ✅ | USART1 中断收发（CubeMX 配了 DMA 但未启用），TIM4 做 3.5 字符帧间隔超时 |
| OLED 显示 | ✅ | I2C2 驱动，实时显示 RAW / 电压 / 氧浓度 |
| 氧浓度计算 | ✅ | 基于能斯特方程，温度补偿 |
| 探头温度检测 | ✅ | K 型热电偶查表 + 冷端补偿：PA1 采 NTC 冷端、PB1 采热端电压 |
| PID 温度控制 | ✅ | PWM 输出加热控制 |
| PLC 模拟量输出 | ✅ | TLC5615 DAC，氧浓度信号输出 |

## 系统指标

| 指标 | 值 | 依据 |
|---|---|---|
| 测氧范围 | 0 ~ 20.6 % | 设计报告实测 |
| 测量精度 | 优于 ±2 %FS | 设计报告实测 |
| 控温精度 | 750 ± 1 ℃ | 设计报告实测 |
| 响应时间 | ≤ 5 s | 设计报告实测 |
| ADC | 16 位，PGA ±2.048 V，62.5 μV/LSB，128 SPS | `App/Src/ads1115.c` 配置 |
| 采样 / 控温 / 通信 / 显示周期 | 100 / 50 / 100 / 100 ms | 代码常量 |
| 队列 | 3 条 × 深度 8，可缓存 800 ms | `App/Src/sensor_zro2_app.c` |

## 系统架构

![系统架构](assets/architecture.png)

分四层：硬件抽象层（STM32 HAL，CubeMX 生成）→ 驱动与协议层（ADS1115 / 能斯特方程 / 两级滤波 / FreeModbus / SSD1306 / TLC5615 / PID）→ 操作系统层（FreeRTOS + CMSIS-RTOS v2）→ 应用层（5 个任务 + 3 条消息队列）。

### 任务划分

任务层面实际创建 7 个线程：CubeMX 的 `defaultTask`（空循环占位）+ 6 个业务线程（5 个用户任务 + Modbus 协议栈轮询）。优先级数值越大越高，取值见 `App/Inc/user_app.h`。

| 线程 | 周期 | 优先级 | 职责 | 位置 |
|---|---|---|---|---|
| ZRO2 采集 | 100 ms（另等 10 ms 转换完成） | 26 | ADS1115 采样 → 两级滤波 → 能斯特方程 → 三路队列 | `App/Src/sensor_zro2_app.c:102` |
| Modbus 应用 | 100 ms | 24 | 最新值写入保持寄存器；读设定温度与加热开关 | `App/Src/mb_app.c:62` |
| Modbus 协议栈 | 1 ms 轮询 | 24 | FreeModbus RTU 状态机 | `App/Src/mb_slave.c:89` |
| OLED 显示 | 10 ms 轮询，数据 100 ms 到达（约 10 Hz） | 28 | 取队列刷显存（阻塞 I2C） | `App/Src/oled_display_app.c:76` |
| PWM 控温 | 50 ms | 25 | PID → TIM3 CH1 占空比，并写 EEPROM | `App/Src/pwm_temp_app.c:83` |
| PLC 输出 | 100 ms | 27 | 氧浓度 → TLC5615 DAC | `App/Src/plc_out_app.c:52` |
| defaultTask | 1 ms | 24 | CubeMX 生成的占位线程，空循环 | `Core/Src/freertos.c:115` |

> **已知取舍（按代码推算，未在硬件上实测）**：显示任务优先级最高，而 `OLED_ShowFrame()` 走阻塞 I2C——一帧约 1 KB，在 400 kHz 下约需 23 ms，传输期间不会让出 CPU，因此刷新时控温与采样周期会被拉长。优化方向：把显示降到最低优先级 + 只刷变化区域 + 给 I2C 加超时。

> 另：LED 闪烁任务已于 2026-06-16 弃用，代码保留在 `App/Src/led_control.c:29` 起的注释中，不参与调度。

各任务的流程图与数据流见 [Docs/软件设计-任务流程.md](Docs/软件设计-任务流程.md)。

## 验证

分三层：能自动跑的、能手工复核的、只能引用历史数据的。

### ① CI 每次 push 自动跑

`make -C tests/host test` 的 33 项断言覆盖能斯特方程、两级滤波、PID 的数值行为；失败会让流水线变红。见 [.github/workflows/ci.yml](.github/workflows/ci.yml)。

### ② 手工复核（不需要硬件）

`App/Src/o2_calc.c` 不依赖 HAL，可直接在主机上编译：

```bash
cat > /tmp/o2_check.c <<'EOF'
#include <stdio.h>
#include "o2_calc.h"
int main(void) {
    printf("%.3f\n", O2_Calculate(0.0f, 700.0f));  /* 预期 2.060 */
    return 0;
}
EOF
gcc -std=c11 -Wall -Wextra -IApp/Inc App/Src/o2_calc.c /tmp/o2_check.c -lm -o /tmp/o2_check
/tmp/o2_check   # 输出 2.060
```

emf = 0 mV、700 ℃ 时输出 `2.060`（单位 0.1 % Vol，见 [Docs/业务逻辑.md](Docs/业务逻辑.md)），换算即 **20.6 %**，与参考气一致——EMF 取负、4 电子、参考气分数三处符号都对。

### ③ 硬件实测（引用自设计报告）

| 项目 | 实测结果 | 方法 |
|---|---|---|
| ADS1115 采集 | 万用表 1.480 V / ADC 换算 1.48324 V | 103 电位器给定输入，AIN0 单端，误差 3.2 mV |
| 测氧范围 | 0 ~ 20.6 % | 参考气 + 标准气比对 |
| 测量精度 | 优于 ±2 %FS | 同上 |
| 控温精度 | 750 ± 1 ℃ | K 型热电偶 + PID/PWM |
| 响应时间 | ≤ 5 s | 标气切换后读数稳定 |
| Modbus 通信 | 连续轮询无错误 | 摩尔信使作为主站轮询 6 个保持寄存器 |

![Modbus 主站读取 6 个保持寄存器](assets/modbus.png)

> 这几项是 2026-06 课程设计答辩时的数据，复现需要标气与整机工装，CI 不覆盖。图中数值：RAW 23255、1453 mV、设定 750 ℃、实测 622 ℃、10.0 %Vol、加热开。

## 硬件平台

- **调试板**: 正点原子 STM32F411 Nano（RCT6，256 KB Flash，链接脚本按此配置）
- **MCU**: STM32F411RCT6 (LQFP64)
- **系统时钟**: 100 MHz（HSI 16 MHz → PLL，M=8 / N=100 / P=2）

### 整机硬件（团队完成）

调试阶段用正点原子 STM32F411 Nano 板；整机是为课程设计单独设计的双面板，包含：

| 模块 | 方案 |
|---|---|
| 主控 | STM32F411RET6（LQFP64，512 KB Flash），8 MHz 晶振；固件按 256 KB 链接，两版都放得下 |
| 电源 | HLK-PM01（220 V AC → 5 V 隔离）+ AMS1117-3.3；Type-C 备用供电 |
| 恒温执行 | EL3083 过零光耦 + BTA16 双向可控硅 + 过零检测（PC817） |
| 人机交互 | 5 路按键 + TM1637 数码管 + 2 路 LED 报警 |
| 存储 / 通信 | AT24C02（I2C1）+ SP3232（RS-232）+ MAX485（RS-485） |
| 前端 | 氧化锆信号调理 + ADS1115 + K 型热电偶 |

原理图与 PCB 属于团队硬件部分，不在本仓库。

### 外设资源

| 外设 | 用途 | 引脚 |
|------|------|------|
| I2C2 | ADS1115 ADC（`0x48`）+ SSD1306 OLED（`0x3C`），共用一条总线 | PB10(SCL), PB9(SDA) |
| I2C1 | EEPROM（`0xA0`，环形记录测量值，见"已知问题"） | PB6(SCL), PB7(SDA) |
| USART1 | Modbus RTU 从站（中断收发） | PA9(TX), PA10(RX) |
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

### 测试（主机侧，不需要 ARM 工具链）

三个核心算法模块不依赖 HAL，可以直接在 PC 上用 gcc 编译测试：

```bash
make -C tests/host test
```

共 33 项断言，覆盖：

| 模块 | 测什么 |
|---|---|
| `o2_calc` | 参考气自洽（0 mV → 20.6%）、EMF 正负的方向性、温度补偿方向、开氏温度与指数越界的保护 |
| `digital_filter` | 滑动平均的窗口语义（未填满时除以实际点数、填满后环形覆盖）、空指针与空缓冲区退化、一阶惯性的首帧直通与 α 越界回落 |
| `pid` | 比例/积分输出、输出限幅、抗积分饱和（积分被钳在输出限幅）、微分跃变、复位 |

### CI

`.github/workflows/ci.yml` 两个 job：

| job | 做什么 |
|---|---|
| `host-tests` | `make -C tests/host test`，算法回归 |
| `firmware` | 装 `gcc-arm-none-eabi`，`cmake --preset Release && cmake --build`，确认固件能交叉编译，并打印 `arm-none-eabi-size` |

### 实测资源占用（CI 上的 Release 构建）

| 项 | 用量 | 占比 |
|---|---|---|
| FLASH | 58,592 B / 256 KB | 22.35 % |
| RAM | 23,968 B / 128 KB | 18.29 % |

工具链 `arm-none-eabi-gcc 14.2.1`（Ubuntu 源）。数字取自 CI 日志，可复现。

## 烧录与调试

使用 CMSIS-DAP 调试器，通过 OpenOCD 烧录与调试。`cmake --preset Debug` 会生成
`build/Debug/compile_commands.json`，可直接供 clangd / VSCode 做索引。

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
├── Docs/                 # 设计文档：业务逻辑、器件手册要点、CubeMX 配置
├── tests/host/           # 主机侧单测（gcc 直接编译，不依赖 ARM 工具链）
├── assets/               # 实拍图与截图（拍摄要求见 assets/README.md）
├── cmake/                # 工具链配置
├── CMakeLists.txt
├── THIRD_PARTY_NOTICES.md # 第三方组件与许可证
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
- [ ] 系统参数掉电保存（当前 EEPROM 只按 50 ms 环形记录测量值，不保存设定温度，见"已知问题"）

## 团队与分工
本项目是「工业过程检测」课程设计。硬件与硬件程序由 5 位队友完成，**软件系统由 [@yitbai](https://github.com/yitbai) 独立设计与实现**，本仓库即软件部分。

| 成员 | 负责 | 对应文件 |
|---|---|---|
| yitbai | FreeRTOS 多任务架构、ADS1115 驱动、两级数字滤波、能斯特方程、Modbus 移植与寄存器映射、SSD1306 显示、TLC5615 输出、PID 任务集成 | `App/` 现有全部代码 |
| 丁飞（组长） | 热电偶补偿电路、PID/PWM 控制算法设计 | `App/Src/pid.c` |
| 陈子悦 | 最小系统、电源设计、硬件整合 | 硬件 |
| 顾奕宸 | DAC 4–20 mA 电流输出电路 | 硬件 |
| 傅信哲 | 氧化锆信号调理电路（滤波、放大、ADC） | 硬件 |
| 胡佳 | 热电偶温度 AD 转换、测温程序、EEPROM 存储 | `App/Src/thermocouple.c` |

分工依据设计报告第 1 章与第 5 章。硬件原理图与 PCB 不在本仓库，故 `Drivers/` 之外的硬件部分无法在此复现。

## 第三方组件

| 组件 | 位置 | 许可证 | 说明 |
|---|---|---|---|
| STM32F4 HAL / CMSIS | `Drivers/` | BSD-3-Clause | STMicroelectronics，随 CubeMX 生成 |
| FreeRTOS 10.3.1 | `Middlewares/Third_Party/FreeRTOS/` | MIT | Amazon.com |
| FreeModbus (RTU) | `lib/modbus/` | BSD-3-Clause | Christian Walter, 2006–2018；STM32 移植层在 `lib/modbus/port/` |
| 波特律动 OLED 驱动 | `lib/oled/` | MIT | keysking（波特律动），已移植到本项目 I2C2 上的 SSD1306 |
| CubeMX 生成代码 | `Core/` | 随 ST HAL | 由 `ZrO2_Analyzer.ioc` 生成，只改 `USER CODE` 区 |

完整许可证文本与归属说明见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

## 已知问题

1. **设定温度只在启动时读一次**：`pwm_temp_app.c:50` 的 `float set_temp = SET_TEMP;` 在任务循环外，通过 Modbus 改设定值后需重启才生效。
2. **EEPROM 写入频率过高**：`save_temp()` 每 50 ms 写 20 字节到 400 字节环形区（20 槽），单槽约 1 s 覆盖一次；按 1e6 次擦写寿命估算，连续运行十几天即到极限。应改为仅设定值变化时写入，或降低频率。
3. **显示任务优先级高于控制回路**：OLED 为阻塞 I2C 刷屏，详见"任务划分"下的说明。

## 许可证

[MIT License](LICENSE) - Copyright (c) 2026 Yiting Bai（[@yitbai](https://github.com/yitbai)）
