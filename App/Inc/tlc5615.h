/**
 * @file tlc5615.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief TLC5615 10 位串行 DAC 驱动头文件。
 *
 *        TLC5615 是三线串行(SPI/QSPI/Microwire 兼容)接口的 10 位电压输出 DAC，
 *        **并非 I2C 器件**。本工程通过硬件 SPI1 发送 16 位数据帧：
 *          - SPI1_SCK  -> SCLK (PA5)
 *          - SPI1_MOSI -> DIN  (PA7)
 *          - GPIO      -> CS   (PA4，User Label = DAC_CS，软件控制)
 *
 *        DAC 输出范围为 0 ~ 2*Vref 电压，再经外部 V/I 变换电路转换为
 *        PLC 标准 4-20mA 电流模拟信号。固件只负责输出 DAC 码，
 *        码值到 4-20mA 的标定取决于外部模拟电路（见 .c 中的标定宏）。
 * @version 0.1
 * @date 2026-06-16
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef __TLC5615_H
#define __TLC5615_H

#include <stdint.h>

/* 10 位 DAC 满量程码值 (1023) */
#define TLC5615_DAC_MAX 0x03FFu

/**
 * @brief TLC5615 初始化
 *        将 CS 置为空闲高电平，并输出 0 码值（上电安全态）。
 *        需在 MX_SPI1_Init() / MX_GPIO_Init() 之后调用。
 */
void TLC5615_Init(void);

/**
 * @brief 向 TLC5615 写入 10 位 DAC 码值
 *
 * @param code 0 ~ 1023，超出范围会被钳位到 TLC5615_DAC_MAX
 *
 * @note 这是最底层的对外接口：将数字信号(10 位码)发送到 TLC5615。
 *       CS 下降沿开始移位，上升沿锁存并更新模拟输出。
 */
void TLC5615_WriteCode(uint16_t code);

/**
 * @brief 按 4-20mA 线性映射输出（便捷接口）
 *
 * @param mA 期望电流，单位 mA，自动钳位到 [4.0, 20.0]
 *
 * @note 依赖 .c 中 TLC5615_CODE_AT_4MA / TLC5615_CODE_AT_20MA 两个标定常量，
 *       必须根据实际外部 V/I 变换电路实测后调整，否则电流不准。
 */
void TLC5615_OutputCurrent(float mA);

#endif /* __TLC5615_H */
