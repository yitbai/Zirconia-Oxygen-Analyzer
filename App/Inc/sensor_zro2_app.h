/**
 * @file adc_sensor.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-16
 * 
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#ifndef ADC_SENSOR_H_
#define ADC_SENSOR_H_

#include "cmsis_os2.h"
#include "ads1115.h"

/// 采集数据投递给 OLED 显示任务的消息队列
extern osMessageQueueId_t ZRO2_OledQueueHandle;
/// 采集数据投递给 Modbus 通信任务的消息队列
extern osMessageQueueId_t ZRO2_MbQueueHandle;

/**
 * @brief ZRO2消息队列结构体
 * 
 */
typedef struct {
    int16_t raw;     ///< Conversion的原始数据
    float current;   ///< 转化后的电压数据(V)
    int error;       ///< 非0表示此采样周期 I2C 通信出错
} ZRO2_Msg_t;

/**
 * @brief 开启氧化锆ADC采集任务
 *        1. 对ads1115初始化
 *        2. 开启adc采集任务，将raw和curr数据放入消息队列
 * @param pga ads1115的增益设置
 */
void ZRO2_Sensor_Start(ADS1115_PGA_t pga);

#endif // ADC_SENSOR_H_
