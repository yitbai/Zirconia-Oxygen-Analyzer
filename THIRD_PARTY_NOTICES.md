# 第三方组件与许可证

本仓库自有代码（`App/`、`Docs/`、工程配置）以 [MIT License](LICENSE) 发布。
`Drivers/`、`Middlewares/`、`lib/` 下为第三方代码或对其的移植，版权归原作者，
按各自许可证使用，列于下表。

---

## 1. STM32F4 HAL 驱动 + CMSIS

- 位置：`Drivers/STM32F4xx_HAL_Driver/`、`Drivers/CMSIS/`
- 版权：Copyright (c) 2017 STMicroelectronics
- 许可证：BSD-3-Clause（见 `Drivers/STM32F4xx_HAL_Driver/LICENSE.txt`）
- 说明：由 STM32CubeMX 6.17.0 按 `ZrO2_Analyzer.ioc` 生成，未修改。

## 2. FreeRTOS Kernel V10.3.1

- 位置：`Middlewares/Third_Party/FreeRTOS/`
- 版权：Copyright (C) 2020 Amazon.com, Inc. or its affiliates
- 许可证：MIT（见 `Middlewares/Third_Party/FreeRTOS/Source/LICENSE`）
- 说明：随 CubeMX 附带，使用 CMSIS-RTOS v2 封装层。

## 3. FreeModbus（RTU 从站协议栈）

- 位置：`lib/modbus/`
- 版权：Copyright (c) 2006–2018 Christian Walter <cwalter@embedded-solutions.at>
- 许可证：BSD-3-Clause（许可证文本保留在各源文件头部）
- 说明：`lib/modbus/port/` 下的 `portserial.c`、`porttimer.c`、`portevent.c`
  是针对 STM32F411 + USART1 + TIM4 的移植层，属于本项目改动部分。

## 4. 波特律动 OLED 驱动（SSD1306）

- 位置：`lib/oled/`
- 作者：keysking（波特律动 / Baud Dance），v1.0，2023-08-19
- 许可证：MIT（见 `lib/oled/Src/oled.c` 文件头）
- 说明：原库针对波特律动 STM32 教学套件编写，本项目已移植：
  固定使用 `hi2c2`，并去掉了对 `main.h` 之外平台头文件的依赖。

## 5. STM32CubeMX 生成部分

- 位置：`Core/`、`cmake/stm32cubemx/`、`startup_stm32f411xe.s`、`STM32F411XX_FLASH.ld`
- 说明：由 STM32CubeMX 生成，遵循 ST 的生成代码许可；本项目仅在
  `/* USER CODE BEGIN */` 与 `/* USER CODE END */` 之间修改。

---

## 关于 `Docs/`

`Docs/` 下只保留自行撰写的笔记。厂商数据手册与开发板原理图（ADS1115、TLC5615、
正点原子 NANO STM32F4 原理图）**不随仓库分发**，请到厂商官网获取：

- ADS1115 / ADS1113：<https://www.ti.com/product/ADS1115>
- TLC5615：<https://www.ti.com/product/TLC5615>
- 正点原子 NANO STM32F4 开发板资料：<https://www.alientek.com>
