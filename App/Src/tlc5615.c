/**
 * @file tlc5615.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief TLC5615 10 位串行 DAC 驱动实现。基于硬件 SPI1 阻塞模式发送：
 *        每次写入一个 16 位帧（高 4 位级联空位填 0 + 10 位数据 + 末 2 位亚 LSB 填 0），
 *        CS 由 GPIO 软件控制，CS 上升沿锁存数据并更新模拟输出。
 *        单次传输仅 16bit（@~6.25MHz 约 2.6us），故采用阻塞收发，简单可靠。
 * @version 0.1
 * @date 2026-06-16
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "tlc5615.h"
#include "spi.h"
#include "main.h" /* DAC_CS_GPIO_Port / DAC_CS_Pin (CubeMX User Label = DAC_CS) */

#define TLC5615_HANDLE          hspi1
/* 一次 16bit 传输的超时时间（ms），实际耗时远小于此值 */
#define TLC5615_XFER_TIMEOUT_MS 10

/* CS 控制：空闲为高，传输期间拉低 */
#define TLC5615_CS_LOW()  HAL_GPIO_WritePin(DAC_CS_GPIO_Port, DAC_CS_Pin, GPIO_PIN_RESET)
#define TLC5615_CS_HIGH() HAL_GPIO_WritePin(DAC_CS_GPIO_Port, DAC_CS_Pin, GPIO_PIN_SET)

/* ------------------------- 4-20mA 输出标定 -------------------------------
 * DAC 码值到 4-20mA 的对应关系由外部 V/I 变换电路与 Vref 决定，
 * 下面两个常量为占位值，必须按实际硬件实测标定后修改！ */
#define TLC5615_CODE_AT_4MA  205u  /* 实测输出 4mA 时对应的 DAC 码 */
#define TLC5615_CODE_AT_20MA 1023u /* 实测输出 20mA 时对应的 DAC 码 */

void TLC5615_Init(void)
{
    TLC5615_CS_HIGH();    /* 空闲时 CS 为高 */
    TLC5615_WriteCode(0); /* 上电输出 0 码值 */
}

void TLC5615_WriteCode(uint16_t code)
{
    if (code > TLC5615_DAC_MAX) {
        code = TLC5615_DAC_MAX;
    }

    /* 16 位移位寄存器结构：高 4 位为级联(DOUT)用空位，单器件填 0；
     * 中间 10 位为数据；末 2 位为亚 LSB(don't care)，填 0。
     * 即把 10 位数据左移 2 位放到低 12 位，MSB 先发。 */
    uint16_t frame = (uint16_t)(code << 2);

    TLC5615_CS_LOW();
    /* SPI1 配置为 16bit 数据宽度，Size=1 表示发送 1 个 16 位帧 */
    (void)HAL_SPI_Transmit(&TLC5615_HANDLE, (uint8_t *)&frame, 1, TLC5615_XFER_TIMEOUT_MS);
    TLC5615_CS_HIGH(); /* CS 上升沿锁存数据并更新输出 */
}

void TLC5615_OutputCurrent(float mA)
{
    if (mA < 4.0f) {
        mA = 4.0f;
    }
    if (mA > 20.0f) {
        mA = 20.0f;
    }

    /* 在 4mA~20mA 之间线性插值得到 DAC 码 */
    float span = (float)(TLC5615_CODE_AT_20MA - TLC5615_CODE_AT_4MA);
    uint16_t code = (uint16_t)((float)TLC5615_CODE_AT_4MA + (mA - 4.0f) / 16.0f * span + 0.5f);

    TLC5615_WriteCode(code);
}
