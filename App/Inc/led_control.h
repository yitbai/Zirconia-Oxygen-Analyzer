/**
 * @file led_control.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 点亮LED灯所需驱动
 * @version 0.1
 * @date 2026-06-10
 * 
 * @copyright Copyright (c) 2026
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

void LED_On(LED_t *led);
void LED_Off(LED_t *led);
void LED_Toggle(LED_t *led);

void task_led_blink_new(int LedQuantity);

#endif /* __LED_CONTROL_H */