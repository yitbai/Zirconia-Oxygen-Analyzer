/**
 * @file led_control.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 板载 LED 开关控制实现
 * @version 0.2
 * @date 2026-06-10
 *       2026-06-16 废弃 LED Blink Task
 * @copyright Copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#include "led_control.h"
#include "cmsis_os2.h"

void LED_On(LED_t *led) {
    GPIO_PinState state = (led->light_state == 1) ? GPIO_PIN_SET : GPIO_PIN_RESET; // 点亮电平
    HAL_GPIO_WritePin(led->led_port, led->led_pin, state);
}

void LED_Off(LED_t *led) {
    GPIO_PinState state = (led->light_state == 1) ? GPIO_PIN_RESET : GPIO_PIN_SET; // 关闭电平
    HAL_GPIO_WritePin(led->led_port, led->led_pin, state);
}

void LED_Toggle(LED_t *led) {
    HAL_GPIO_TogglePin(led->led_port, led->led_pin);
}

/* --------- 弃用 LED 闪烁测试任务 ---------------
osThreadId_t ledBlinkTaskHandle = NULL;

osThreadAttr_t ledBlinkTaskAttr = {
    .name = "LED Blink Task",
    .priority = osPriorityNormal,
    .stack_size = 128 * 4 // 128 words (512 bytes)
};

void task_led_blink_run(void *argument) {
    int num = *(int *)argument - 1;
    while (1) {
        num = (num + 1) % 4; // 循环控制4个LED灯
        LED_Toggle(&leds[num]);
        osDelay(500); // 500ms delay
    }
}

void task_led_blink_new(int LedQuantity) {
    LedQuantity = 4;
    int argument = LedQuantity;
    ledBlinkTaskHandle = osThreadNew(task_led_blink_run, &argument, &ledBlinkTaskAttr);
}
*/
