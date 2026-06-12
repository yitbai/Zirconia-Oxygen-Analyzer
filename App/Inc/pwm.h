/**
 * @file pwm.h
 * @author 丁飞
 * @brief 
 * @version 0.1
 * @date 2026-06-12
 * 
 */

#ifndef __PWM_H
#define __PWM_H

#include "stm32f4xx_hal.h"

// PWM 参数
#define PWM_PERIOD          1000    // 周期值 (1kHz)
#define PWM_MAX_DUTY        1000    // 最大占空比 (100%)
#define PWM_MIN_DUTY        0       // 最小占空比 (0%)

// 初始化 PWM (使用 TIM4_CH1, PD12)
void PWM_Init(void);

// 设置 PWM 占空比 (0~1000)
void PWM_Set_Duty(uint16_t duty);

// 获取当前占空比
uint16_t PWM_Get_Duty(void);

// 停止 PWM
void PWM_Stop(void);

#endif
