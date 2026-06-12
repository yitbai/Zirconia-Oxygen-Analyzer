/**
 * @file task_temp_ctrl.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 探头温度闭环控制任务实现。
 *        周期读取探头温度与上位机设定温度，经 PID 运算后输出 PWM 占空比。
 *        上位机加热开关关闭时停止加热并重置 PID。
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 */

#include "task_temp_ctrl.h"
#include "cmsis_os2.h"
#include "pid.h"
#include "pwm.h"
#include "thermocouple.h"
#include "mb_comm.h"

/* 任务周期 (ms) */
#define TEMP_CTRL_PERIOD_MS   1000
/* PID 经验参数 */
#define PID_KP   2.0f
#define PID_KI   0.5f
#define PID_KD   0.1f
/* PID 输出范围，直接映射 PWM 占空比 0~1000 */
#define PID_OUT_MAX   (float)PWM_MAX_DUTY
#define PID_OUT_MIN   0.0f
/* PID 时间常数 (s)，等于任务周期 */
#define PID_DT   (TEMP_CTRL_PERIOD_MS / 1000.0f)

static osThreadId_t tempCtrlTaskHandle = NULL;

static const osThreadAttr_t tempCtrlTaskAttr = {
    .name = "Temp Ctrl Task",
    .priority = osPriorityNormal,
    .stack_size = 256 * 4
};

static void task_temp_ctrl_run(void *argument)
{
    (void)argument;

    PID_Controller pid;
    PID_Init(&pid, PID_KP, PID_KI, PID_KD, PID_OUT_MAX, PID_OUT_MIN);

    for (;;) {
        if (mb_comm_get_heating_switch() == 0) {
            PWM_Stop();
            PID_Reset(&pid);
        } else {
            float set_temp  = (float)mb_comm_get_probe_set_temp();
            float real_temp = get_temp();

            mb_comm_set_probe_real_temp((uint16_t)real_temp);

            float output = PID_Compute(&pid, set_temp, real_temp, PID_DT);

            uint16_t duty = (uint16_t)output;
            if (duty > PWM_MAX_DUTY) duty = PWM_MAX_DUTY;

            PWM_Set_Duty(duty);
        }

        osDelay(TEMP_CTRL_PERIOD_MS);
    }
}

void task_temp_ctrl_new(void)
{
    tempCtrlTaskHandle = osThreadNew(task_temp_ctrl_run, NULL, &tempCtrlTaskAttr);
}
