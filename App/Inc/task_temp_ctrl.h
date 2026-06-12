/**
 * @file task_temp_ctrl.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 探头温度闭环控制任务。PID 调节加热 PWM 占空比，
 *        受上位机加热开关控制启停。
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 */

#ifndef TASK_TEMP_CTRL_H
#define TASK_TEMP_CTRL_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 创建温度控制任务。
 *        需在 mb_comm_init() 之后调用（依赖 Modbus 寄存器读写接口）。
 */
void task_temp_ctrl_new(void);

#ifdef __cplusplus
}
#endif

#endif /* TASK_TEMP_CTRL_H */
