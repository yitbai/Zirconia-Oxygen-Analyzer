/**
 * @file sensor_zro2_app.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 氧化锆传感器的应用层采集任务
 *        通过读取ads1115的数据，转化为电流信号
 *        采集数据分别放入两个消息队列，供modbus和oled屏幕消费
 * @version 0.2.1
 * @date 2026-06-16
 *       2026-06-17 v0.2 新增为两个独立队列，避免两个消费者竞争
 *                  v0.2.1 新增氧气浓度计算的消息队列
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#include "mb_app.h"
#include "stm32f4xx_hal.h"
#include "user_app.h"
#include "cmsis_os2.h"
#include "digital_filter.h"

#define SENSOR_SAMPLE_INTERVAL 100
#define ZRO2_FILTER_MEAN_WINDOW 8
#define ZRO2_FILTER_INERTIA_ALPHA 0.2f

/* ----------- Task ------------------ */

osThreadAttr_t Zro2_Sensor_Attr = {
  .name = "Zro2_sensor_collect",
  .stack_size = 256 * 4,
  .priority = ADS_SENSOR_PRIORITY,
};

/// 采集数据投递给 OLED 显示任务的消息队列
osMessageQueueId_t ZRO2_OledQueueHandle = NULL;
/// 采集数据投递给 Modbus 通信任务的消息队列
osMessageQueueId_t ZRO2_MbQueueHandle = NULL;
/// 采集数据投递给 PLC 标准信号输出的消息队列
osMessageQueueId_t ZRO2_PlcQueueHandle = NULL;

/**
 * @brief 开启ZRO2的循环采样任务
 *        将采集数据分别投递到 OLED 与 Modbus 两个消息队列
 * @param argument 传入的 ADS1115 增益设置（ADS1115_PGA_t）
 */
void ZRO2_Sensor_Task(void* argument)
{
  ADS1115_PGA_t pga = (ADS1115_PGA_t)(uint32_t)argument;
  static DigitalFilter_Mean_t meanFilter;
  static DigitalFilter_Inertia_t inertiaFilter;
  static float meanBuffer[ZRO2_FILTER_MEAN_WINDOW];

  /// 调度器已启动，此处再做依赖 I2C/信号量的硬件配置
  ADS1115_SetPGA(pga);
  DigitalFilter_MeanInit(&meanFilter, meanBuffer, ZRO2_FILTER_MEAN_WINDOW);
  DigitalFilter_InertiaInit(&inertiaFilter, ZRO2_FILTER_INERTIA_ALPHA);

  for(;;) {
    ZRO2_Msg_t msg;
    float voltage;
    float meanVoltage;

    ADS1115_StartMeasure();
    osDelay(ADS1115_CONV_DELAY_MS); ///< 等待转换完成

    msg.raw = ADS1115_ReadConversion();
    voltage = ADS1115_RawToVoltage(msg.raw);

    /*--------------数字滤波-----------------------------------------------------*/

    meanVoltage = DigitalFilter_MeanUpdate(&meanFilter, voltage);
    msg.current = DigitalFilter_InertiaUpdate(&inertiaFilter, meanVoltage);

    /*------------------氧浓度计算---------------------*/

    float emf_v = msg.current;
    float temp_c = SET_TEMP;
    float o2 = O2_Calculate(emf_v, temp_c);
    if (o2 >= 0.0f) {
      msg.o2 = o2;
    }else{
      msg.o2 = 99;
    }

    /// 同一份数据分别投递给三个消费者，互不影响
    (void)osMessageQueuePut(ZRO2_OledQueueHandle, &msg, 0, 0);
    (void)osMessageQueuePut(ZRO2_MbQueueHandle, &msg, 0, 0);
    (void)osMessageQueuePut(ZRO2_PlcQueueHandle, &msg, 0, 0);

    osDelay(SENSOR_SAMPLE_INTERVAL); ///< 采样周期
  }
}

void ZRO2_Sensor_Start(ADS1115_PGA_t pga)
{
    /// 1. 创建同步对象（信号量/互斥锁）——非阻塞，可在调度器启动前执行
    ADS1115_Init();
    /// 2. 创建三个消息队列：分别供 OLED 显示、 Modbus 通信与氧气浓度计算使用
    ZRO2_OledQueueHandle = osMessageQueueNew(8, sizeof(ZRO2_Msg_t), NULL);
    ZRO2_MbQueueHandle   = osMessageQueueNew(8, sizeof(ZRO2_Msg_t), NULL);
    ZRO2_PlcQueueHandle  = osMessageQueueNew(8, sizeof(ZRO2_Msg_t), NULL);
    /// 3. 循环采集任务（硬件配置在任务体内完成，确保调度器已启动）
    osThreadNew(ZRO2_Sensor_Task, (void *)(uint32_t)pga, &Zro2_Sensor_Attr);
}
