/**
 * @file sensor_zro2_app.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 氧化锆传感器的应用层采集任务
 *        通过读取ads1115的数据，转化为电流信号
 *        采集数据分别放入两个消息队列，供modbus和oled屏幕消费
 * @version 0.2.1
 * @date 2026-06-16
 *       2026-06-17 v0.2 新增为两个独立队列，避免两个消费者竞争
 *       2026-06-19 v0.2.2 新增给PLC输出的消息队列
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
/// 采集数据投递给 PLC输出的消息队列
extern osMessageQueueId_t ZRO2_PlcQueueHandle;

/**
 * @brief ZRO2消息队列结构体
 * 
 */
typedef struct {
  int16_t raw;     ///< Conversion的原始数据
  float current;   ///< 转化后的电压数据(V)
  float o2;
} ZRO2_Msg_t;

/**
 * @brief 开启氧化锆ADC采集任务
 *        1. 对ads1115初始化
 *        2. 开启adc采集任务，将raw和curr数据放入消息队列
 * @param pga ads1115的增益设置
 */
void ZRO2_Sensor_Start(ADS1115_PGA_t pga);

#endif // ADC_SENSOR_H_
