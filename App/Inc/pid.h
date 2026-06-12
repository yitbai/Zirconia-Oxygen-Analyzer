/**
 * @file pid.h
 * @author 丁飞
 * @brief 
 * @version 0.1
 * @date 2026-06-12 
 */


#ifndef __PID_H
#define __PID_H

#include <stdint.h>

typedef struct {
    float Kp;          // 比例系数
    float Ki;          // 积分系数
    float Kd;          // 微分系数
    float prev_error;  // 上一次误差
    float integral;    // 积分累积值
    float out_max;     // 输出最大值
    float out_min;     // 输出最小值
} PID_Controller;

// 初始化 PID
void PID_Init(PID_Controller *pid, float Kp, float Ki, float Kd, float out_max, float out_min);

// 计算 PID 输出
float PID_Compute(PID_Controller *pid, float setpoint, float measurement, float dt);

// 重置 PID (清除积分项)
void PID_Reset(PID_Controller *pid);

#endif
