/**
 * @file ads1115.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 使用ADS1115进行模拟信号采集的驱动头文件
 *
 *        仅做对ADS1115的操作封装，供应用层调用。
 *
 *        采用 I2C2 中断模式收发，内部用信号量将异步传输封装为同步接口。
 * @version 0.1
 * @date 2026-06-11
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef __ADS1115_H
#define __ADS1115_H

#include <stdint.h>
#include "cmsis_os2.h"

extern osMutexId_t i2c2_mutex;

#define ADS1115_ADDR (0x48 << 1) // I2C地址，左移1位以适应HAL库的要求

#define ADS1115_REG_CONVERSION 0x00 // 转换结果寄存器地址
#define ADS1115_REG_CONFIG 0x01 // 配置寄存器地址

/* 配置寄存器各字段（详见数据手册 Table 8 / Table 9） */
#define ADS1115_OS_SINGLE        0x8000 // 写1启动一次单次转换
#define ADS1115_MUX_AIN0         0x4000 // 单端输入：AINP = AIN0, AINN = GND
#define ADS1115_MODE_SINGLE      0x0100 // 单次测量模式（掉电后单次转换）
#define ADS1115_DR_128SPS        0x0080 // 数据速率 128 SPS（默认）
#define ADS1115_COMP_QUE_DISABLE 0x0003 // 关闭比较器（默认），ALERT/RDY 引脚高阻

/* 128 SPS 单次转换约需 7.8ms，留出余量后的等待时间（ms） */
#define ADS1115_CONV_DELAY_MS    10

/* 可编程增益放大器设置 */
typedef enum {
    ADS1115_PGA_6_144 = 0x0000, // ±6.144V
    ADS1115_PGA_4_096 = 0x0200,   // ±4.096V
    ADS1115_PGA_2_048 = 0x0400,   // ±2.048V (默认)
    ADS1115_PGA_1_024 = 0x0600,   // ±1.024V
    ADS1115_PGA_0_512 = 0x0800,   // ±0.512V
    ADS1115_PGA_0_256 = 0x0A00   // ±0.256V
} ADS1115_PGA_t;

/**
 * @brief ADS1115 初始化
 *        仅创建传输同步信号量与 I2C2 总线互斥锁（非阻塞，可在调度器启动前调用）。
 *        实际写配置寄存器请在任务上下文中调用 ADS1115_SetPGA()。
 */
void ADS1115_Init(void);
/**
 * @brief 设置ADS1115内部PGA增益
 *        使用单次测量模式
 * @param pga 增益大小
 */
void ADS1115_SetPGA(ADS1115_PGA_t pga);

/**
 * @brief ADS1115 开始一次单次测量（向配置寄存器写入 OS=1）
 *        函数返回后转换已启动，需等待 ADS1115_CONV_DELAY_MS 再读取结果。
 */
void ADS1115_StartMeasure(void);

/**
 * @brief 读取ADS1115转换寄存器数据
 *
 * @return int16_t 16位寄存器值（有符号）
 */
int16_t ADS1115_ReadConversion(void);

/**
 * @brief 将原始转换值按当前增益换算为电压
 *
 * @param raw ADS1115_ReadConversion() 返回的原始值
 * @return float 电压值，单位 V
 */
float ADS1115_RawToVoltage(int16_t raw);

#endif /* __ADS1115_H */
