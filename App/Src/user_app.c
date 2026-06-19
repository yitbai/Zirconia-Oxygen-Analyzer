/**
 * @file user_app.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 用于管理RTOS任务
 * @version 0.2
 * @date 2026-06-15
 *       2026-06-17 v0.2 将全局变量资源在此统一管理
 *                       应用层简化为ZRO2_Sensor_Start、Mb_Comm_Start、
 *                       Oled_Display_Start 三个用户任务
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
  Pwm_Temp_Ctrl_Start();   ///< 探头温度PWM控制
  Plc_Output_Start();     ///< 使用tlc5615输出氧含量
}