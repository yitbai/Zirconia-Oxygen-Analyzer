/**
 * @file task_i2c.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 使用 I2C 采集 ads1115 任务相关头文件。
 *
 *        ADS1115 采样的应用层：
 *        1. 创建 "ADS1115 Task" 用于周期性采样
 *        2. 将 ads1115 的转换寄存器原始数据放入 adsDataQueueHandle 消息队列
 *
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef TASK_I2C_H_
#define TASK_I2C_H_

#include <stdint.h>
#include "cmsis_os2.h"

/**
 * @brief 创建 ADS1115 采集任务及其数据消息队列。
 *        在 FreeRTOS 初始化阶段调用一次。
 */
void task_i2c_new(void);

/**
 * @brief 获取 ADS1115 采样数据队列句柄。
 *        队列元素类型为 int16_t（原始转换值），消费者可用
 *        ADS1115_RawToVoltage() 换算为电压。
 *
 * @return osMessageQueueId_t 队列句柄，未创建时为 NULL
 */
osMessageQueueId_t task_i2c_get_queue(void);

#endif // TASK_I2C_H_
