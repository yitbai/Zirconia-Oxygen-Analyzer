/**
 * @file oled_display.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief OLED显示任务 - 通过消息队列接收温度和电流数据并实时刷新
 * @version 0.2
 * @date 2026-06-16
 *       2026-06-19 新增氧气浓度显示
 * @copyright Copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "oled_display_app.h"
#include "cmsis_os2.h"
#include "oled.h"
#include "sensor_zro2_app.h"
#include "user_app.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/*----------------- 任务 ---------------*/

osThreadId_t OledDisplayHandle = NULL;

osThreadAttr_t OledDisplayAttr = {
  .name = "Oled Display",
  .stack_size = 256 * 4,
  .priority = OLED_DISPLAY_PRIORITY,
};


static void OLED_DisplayRefresh(ZRO2_Msg_t msg)
{
  char buf[24];

  OLED_NewFrame();

  snprintf(buf, sizeof(buf), "RAW: %d", msg.raw);
  OLED_PrintASCIIString(0, 0, buf, &afont16x8, OLED_COLOR_NORMAL);

  snprintf(buf, sizeof(buf), "Volt: %.2f mV", msg.current * 1000.0f);
  OLED_PrintASCIIString(0, 20, buf, &afont16x8, OLED_COLOR_NORMAL);

  snprintf(buf, sizeof(buf), "O2: %.1f %%Vol", msg.o2 * 10.0f);
  OLED_PrintASCIIString(0, 40, buf, &afont16x8, OLED_COLOR_NORMAL);

  OLED_ShowFrame();
}

void Oled_Display_Task(void *argument)
{
  (void)argument;

  ZRO2_Msg_t msg;
  osStatus_t status;

  OLED_Init(); ///< 调度器已启动，在任务内初始化 OLED（依赖 I2C 互斥锁）

  for (;;)
  {
    status = osMessageQueueGet(ZRO2_OledQueueHandle, &msg, NULL, 100);

    if (status == osOK)
    {
      OLED_DisplayRefresh(msg);
    }
    osDelay(10);
  }
}



void Oled_Display_Start()
{
  /// OLED 初始化已移入任务体（OLED_Init 依赖 I2C 互斥锁，须在调度器启动后执行）
  OledDisplayHandle = osThreadNew(Oled_Display_Task, NULL, &OledDisplayAttr);
}