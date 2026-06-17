/**
 * @file user_app.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 用户程序入口、用户任务优先级定义
 * @version 0.2
 * @date 2026-06-15
 *       2026-06-16 新增用户任务优先级统一管理
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#ifndef USER_APP_H_
#define USER_APP_H_

#include "main.h"
#include "ads1115.h"
#include "led_control.h"
#include "mb_slave.h"
#include "mb_app.h"
#include "oled_display_app.h"
#include "sensor_zro2_app.h"
#include "cmsis_os2.h"
#include "thermocouple.h"
#include "pid.h"
#include "pwm.h"
#include "pwm_temp_app.h"
#include "o2_sensor.h"
#include "tlc5615.h"
#include "plc_output_app.h"

enum USER_TASK_PRIORITY {
  MB_COMM_PRIORITY = 24,
  PWM_TEMO_CTRL_PRIORITY,
  ADS_SENSOR_PRIORITY,
  PLC_OUTPUT_PRIORITY,
  OLED_DISPLAY_PRIORITY,
};

void User_App_Init(void);


#endif // USER_APP_H_