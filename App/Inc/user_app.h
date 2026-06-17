/**
 * @file user_app.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-15
 * 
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

enum USER_TASK_PRIORITY {
    MB_COMM_PRIORITY = 24,
    ADS_SENSOR_PRIORITY,
    OLED_DISPLAY_PRIORITY,
};

void User_App_Init(void);


#endif // USER_APP_H_