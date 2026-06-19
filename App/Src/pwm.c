/**
 * @file pwm.c
 * @author 丁飞
 * @brief 
 * @version 0.1
 * @date 2026-06-12
 * 
 * 
 */

#include "pwm.h"

extern TIM_HandleTypeDef htim3;  // CubeMX 生成的 TIM1 句柄 (CH1 PA6 加热器PWM)

static uint16_t current_duty = 0;

void PWM_Init(void) {
    // 启动 PWM
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    current_duty = 0;
}

void PWM_Set_Duty(uint16_t duty) {
    // 限幅
    if (duty > PWM_MAX_DUTY) duty = PWM_MAX_DUTY;
    if (duty < PWM_MIN_DUTY) duty = PWM_MIN_DUTY;

    // 设置比较值 (占空比 = duty / PWM_PERIOD * 100%)
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, duty);
    current_duty = duty;
}

uint16_t PWM_Get_Duty(void) {
    return current_duty;
}

void PWM_Stop(void) {
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
    current_duty = 0;
}
