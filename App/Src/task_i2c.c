/**
 * @file task_i2c.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief ADS1115 采集任务实现。任务循环：启动单次转换 -> 等待转换完成
 *        -> 读取结果 -> 投递到消息队列。I2C 收发使用中断模式（见 ads1115.c）。
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "task_i2c.h"
#include "ads1115.h"
#include "modbus_app.h"

/* 两次采样之间的间隔（ms） */
#define ADS1115_SAMPLE_PERIOD_MS 100
/* 数据队列深度（采样值个数） */
#define ADS1115_QUEUE_DEPTH      8

static osThreadId_t       i2cTaskHandle = NULL;
static osMessageQueueId_t adsDataQueueHandle = NULL;

static const osThreadAttr_t i2cTaskAttr = {
    .name = "ADS1115 Task",
    .priority = osPriorityNormal,
    .stack_size = 256 * 4 /* 256 words (1 KB) */
};

static void task_i2c_run(void *argument)
{
    (void)argument;

    ADS1115_Init();

    for (;;) {
        ADS1115_StartMeasure();              /* 写配置寄存器，OS=1 启动单次转换 */
        osDelay(ADS1115_CONV_DELAY_MS);      /* 等待转换完成（128SPS 约 7.8ms）*/

        int16_t raw = ADS1115_ReadConversion();

        /* 队列满时丢弃最旧策略由消费者保证，这里非阻塞投递，满则丢弃本次采样。 */
        (void)osMessageQueuePut(adsDataQueueHandle, &raw, 0, 0);

        /* 同步到 Modbus 保持寄存器，供上位机读取（按位拷贝，主机端按有符号解释）。 */
        int16_t mv = (int16_t)(ADS1115_RawToVoltage(raw) * 1000.0f);
        MB_App_SetHolding(MB_APP_REG_ADS1115_RAW, (uint16_t)raw);
        MB_App_SetHolding(MB_APP_REG_ADS1115_MV, (uint16_t)mv);

        osDelay(ADS1115_SAMPLE_PERIOD_MS);
    }
}

osMessageQueueId_t task_i2c_get_queue(void)
{
    return adsDataQueueHandle;
}

void task_i2c_new(void)
{
    adsDataQueueHandle = osMessageQueueNew(ADS1115_QUEUE_DEPTH, sizeof(int16_t), NULL);
    i2cTaskHandle = osThreadNew(task_i2c_run, NULL, &i2cTaskAttr);
}
