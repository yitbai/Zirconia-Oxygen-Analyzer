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

void User_App_Init( )
{
    /* ---- 1. FreeRTOS Task_New ------- */
    //task_led_blink_new(4);
    MB_App_Init();
    task_i2c_new();
    mb_comm_init();
    TLC5615_Init();         /* DAC 输出：CS 置高 + 上电输出 0 */
}