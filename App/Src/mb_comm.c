/**
 * @file mb_comm.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief Modbus 通信集中管理模块实现。
 *        - 从 ADS1115 数据队列读取采样值并同步到保持寄存器
 *        - 提供接口供外部任务读写温度/浓度/加热开关等寄存器
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "mb_comm.h"
#include "task_i2c.h"
#include "ads1115.h"
#include "modbus_app.h"
#include "oled_display.h"
#include "cmsis_os2.h"

#define MB_COMM_TASK_PERIOD_MS  100

static osThreadId_t mbCommTaskHandle = NULL;

static const osThreadAttr_t mbCommTaskAttr = {
    .name = "MB Comm Task",
    .priority = osPriorityNormal,
    .stack_size = 256 * 4
};

static void task_mb_comm_run(void *argument)
{
    (void)argument;

    osMessageQueueId_t queue = task_i2c_get_queue();

    for (;;) {
        int16_t raw;
        if (osMessageQueueGet(queue, &raw, NULL, 0) == osOK) {
            int16_t mv = (int16_t)(ADS1115_RawToVoltage(raw) * 1000.0f);
            MB_App_SetHolding(MB_APP_REG_ADS1115_RAW, (uint16_t)raw);
            MB_App_SetHolding(MB_APP_REG_ADS1115_MV, (uint16_t)mv);

            float f_raw = (float)raw;
            float f_mv  = (float)mv;
            osMessageQueuePut(tempQueueHandle, &f_raw, 0, 0);
            osMessageQueuePut(currQueueHandle, &f_mv,  0, 0);
        }

        osDelay(MB_COMM_TASK_PERIOD_MS);
    }
}

void mb_comm_init(void)
{
    mbCommTaskHandle = osThreadNew(task_mb_comm_run, NULL, &mbCommTaskAttr);
}

void mb_comm_set_probe_set_temp(uint16_t val)
{
    MB_App_SetHolding(MB_APP_REG_PROBE_SET_TEMP, val);
}

void mb_comm_set_probe_real_temp(uint16_t val)
{
    MB_App_SetHolding(MB_APP_REG_PROBE_REAL_TEMP, val);
}

void mb_comm_set_o2_concentration(uint16_t val)
{
    MB_App_SetHolding(MB_APP_REG_O2_CONCENTRATION, val);
}

uint16_t mb_comm_get_heating_switch(void)
{
    return MB_App_GetHolding(MB_APP_REG_HEATING_SWITCH);
}
