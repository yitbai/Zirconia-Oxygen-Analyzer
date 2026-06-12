/**
 * @file pid.c
 * @author 丁飞
 * @brief 
 * @version 0.1
 * @date 2026-06-12
 * 
 * 
 */

#include "pid.h"

void PID_Init(PID_Controller *pid, float Kp, float Ki, float Kd, float out_max, float out_min) {
      pid->Kp = Kp;           // 设置比例系数
      pid->Ki = Ki;           // 设置积分系数
      pid->Kd = Kd;           // 设置微分系数
      pid->prev_error = 0;    // 上一次误差初始为0
      pid->integral = 0;      // 积分累积值初始为0
      pid->out_max = out_max; // 输出上限
      pid->out_min = out_min; // 输出下限
}

float PID_Compute(PID_Controller *pid, float setpoint, float measurement, float dt) {
    // 1. 计算误差
    float error = setpoint - measurement;    // 设定值 - 实际值

    // 2. 积分项 (带抗积分饱和)
    pid->integral += error * dt;            // 累加误差 × 时间
    if (pid->integral > pid->out_max) pid->integral = pid->out_max;         // 上限饱和
    if (pid->integral < pid->out_min) pid->integral = pid->out_min;         // 下限饱和

    // 3. 微分项
    float derivative = (error - pid->prev_error) / dt;            // 误差变化率
    pid->prev_error = error;                                      // 保存当前误差供下次计算

    // 4. 计算输出
    float output = pid->Kp * error + pid->Ki * pid->integral + pid->Kd * derivative;

    // 5. 输出限幅
    if (output > pid->out_max) output = pid->out_max;
    if (output < pid->out_min) output = pid->out_min;

    return output;
}

void PID_Reset(PID_Controller *pid) {
    pid->integral = 0;                          // 清除积分累积
    pid->prev_error = 0;                        // 清除上一次误差
}
