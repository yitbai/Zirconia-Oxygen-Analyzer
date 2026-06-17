/**
 * @file led_control.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 板载 LED灯 驱动，用于指示状态外部调用
 * @version 0.2
 * @date 2026-06-10
 *       2026-06-16 废弃 led_blink 任务
 * @copyright Copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#ifndef __LED_CONTROL_H
#define __LED_CONTROL_H

#include "main.h"

typedef struct {
    // Add LED control related members here
    GPIO_TypeDef *led_port; // LED灯连接的GPIO端口
    uint16_t led_pin; // LED灯连接的引脚
    int light_state; // LED灯点亮时的电平，0表示关闭，1表示点亮
} LED_t;

extern const LED_t leds[4];

void LED_On(LED_t *led);
void LED_Off(LED_t *led);
void LED_Toggle(LED_t *led);

/* 废弃测试Task
void task_led_blink_new(int LedQuantity);
*/

#endif /* __LED_CONTROL_H */
