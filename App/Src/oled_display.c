/**
 * @file oled_display.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief OLED显示任务 - 通过消息队列接收温度和电流数据并实时刷新
 * @version 0.1
 * @date 2026-06-13
 *
 * @copyright Copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "oled_display.h"
#include "oled.h"
#include "stdio.h"

osMessageQueueId_t tempQueueHandle;
osMessageQueueId_t currQueueHandle;

static float temperature = 0.0f;
static float current = 0.0f;

static void OLED_DisplayRefresh(void)
{
    char buf[24];

    OLED_NewFrame();

    snprintf(buf, sizeof(buf), "Temp: %.1f C", temperature);
    OLED_PrintASCIIString(0, 0, buf, &afont16x8, OLED_COLOR_NORMAL);

    snprintf(buf, sizeof(buf), "Curr: %.2f A", current);
    OLED_PrintASCIIString(0, 20, buf, &afont16x8, OLED_COLOR_NORMAL);

    OLED_ShowFrame();
}

void OLED_DisplayTask(void *argument)
{
    (void)argument;
    float val;

    OLED_Init();
    OLED_DisplayRefresh();

    for (;;)
    {
        if (osMessageQueueGet(tempQueueHandle, &val, NULL, 100) == osOK)
        {
            temperature = val;
            OLED_DisplayRefresh();
        }

        if (osMessageQueueGet(currQueueHandle, &val, NULL, 0) == osOK)
        {
            current = val;
            OLED_DisplayRefresh();
        }
    }
}
