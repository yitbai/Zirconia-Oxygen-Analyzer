/**
 * @file user_app.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 用于管理RTOS任务
 * @version 0.1
 * @date 2026-06-15
 * 
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#include "user_app.h"

osThreadAttr_t OLED_DisplayTask_Attr = {
  .name = "OLED_Display",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

void User_App_Init( )
{
    /* ---- 1. FreeRTOS Task_New ------- */
    //task_led_blink_new(4);
    MB_App_Init();
    task_i2c_new();
    tempQueueHandle = osMessageQueueNew(4, sizeof(float), NULL);
    currQueueHandle = osMessageQueueNew(4, sizeof(float), NULL);
    mb_comm_init();
    osThreadNew(OLED_DisplayTask, NULL, &OLED_DisplayTask_Attr);
}