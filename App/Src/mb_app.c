/**
 * @file mb_comm.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 使用 Modbus 与上位机通信。负责：
 *        - 将 ads1115 的采样数据写入保存寄存器
 *            1. 从 ZRO2_QueueHandle 消息队列获得原始数据
 *            2. 原始数据写入 modbus MB_APP_REG_ADS1115_RAW 寄存器
 *            3. 转化后电流数据写入 MB_APP_REG_ADS1115_MV
 *        - 读取上位机的设定数据并写入全局变量
 *            1. 探头温度设定值：读
 *            2. 开关状态：读
 * @version 0.2.1
 * @date 2026-06-12
 *       2026-06-16 v0.2 重构为应用层业务实现
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "mb_app.h"
#include "sensor_zro2_app.h"
#include "stm32f4xx_hal.h"
#include "user_app.h"
#include "cmsis_os2.h"

#define MB_COMM_TASK_PERIOD_MS  100

/*------------- 任务 ---------------*/

static osThreadId_t mbCommTaskHandle = NULL;

static const osThreadAttr_t mbCommTaskAttr = {
  .name = "MB Comm Task",
  .priority = MB_COMM_PRIORITY,
  .stack_size = 256 * 4
};

static void Mb_Comm_Task(void *argument)
{
  (void)argument;

  ZRO2_Msg_t msg;
  osStatus_t status;

  for (;;) {
    status = osMessageQueueGet(ZRO2_MbQueueHandle, &msg, NULL, 100);
    if (status == osOK) {
      MB_App_SetHolding(MB_APP_REG_ADS1115_RAW, (uint16_t)msg.raw);
      MB_App_SetHolding(MB_APP_REG_ADS1115_MV, (uint16_t)(msg.current * 1000.0f));
      MB_App_SetHolding(MB_APP_REG_O2_CONCENTRATION, (uint16_t)(msg.o2 * 10.0f));
    }

    SET_TEMP = mb_comm_get_probe_set_temp();
    HEAT_ENABLE = mb_comm_get_heating_switch();

    osDelay(MB_COMM_TASK_PERIOD_MS);
  }
}

void Mb_Comm_Start(void)
{
  MB_App_Init();
  mbCommTaskHandle = osThreadNew(Mb_Comm_Task, NULL, &mbCommTaskAttr);
}


