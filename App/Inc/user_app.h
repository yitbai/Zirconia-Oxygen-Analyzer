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
#include "mb_comm.h"
#include "modbus_app.h"
#include "task_i2c.h"
#include "task_temp_ctrl.h"

void User_App_Init(void);


#endif // USER_APP_H_