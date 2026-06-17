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

const LED_t leds[4] = {
    {GPIOC, LED0_Pin, 0},
    {GPIOC, LED1_Pin, 0},
    {GPIOC, LED2_Pin, 0},
    {GPIOC, LED3_Pin, 0}
};

/// 读取上位机的氧化锆探头设定温度值
volatile uint16_t SET_TEMP;
/// 获取上位机的加热指令
volatile uint16_t HEAT_ENABLE;

void User_App_Init( )
{
  /* ---- 1. FreeRTOS Task_New ------- */
  ZRO2_Sensor_Start(ADS1115_PGA_2_048);
  Mb_Comm_Start();
  Oled_Display_Start();
}