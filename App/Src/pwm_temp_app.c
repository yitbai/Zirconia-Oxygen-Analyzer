/**
 * @file pwm_temp_app.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-17
 * 
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#include "cmsis_os2.h"
#include "mb_app.h"
#include "pwm.h"
#include "user_app.h"
#include "pwm_temp_app.h"

extern float get_temp(void);        /* 获取温度值 */
extern void save_temp(float temp);  /* 保存温度到EEPROM */
extern void send_temp(float temp);  /* 串口发送温度数据 */
extern void read_eeprom_data(void); /* 从EEPROM读取上次保存的数据 */

/* 任务周期 (ms) */
#define PWM_TEMP_CTRL_INTERVAL_MS     50
/* PID 经验参数 */
#define PID_KP   2.0f
#define PID_KI   0.5f
#define PID_KD   0.1f
/* PID 输出范围，直接映射 PWM 占空比 0~1000 */
#define PID_OUT_MAX   (float)PWM_MAX_DUTY
#define PID_OUT_MIN   0.0f
/* PID 时间常数 (s)，等于任务周期 */
#define PID_DT   (PWM_TEMP_CTRL_INTERVAL_MS / 1000.0f)

/*------------- Task ---------------*/

osThreadId_t PwmTempCtrlHande = NULL;

osThreadAttr_t PwmTempCtrlAttr = {
  .name = "PWM Temp Ctrl",
  .stack_size = 256 * 4,
  .priority = PWM_TEMO_CTRL_PRIORITY,
};

void PwmTempCtrlTask(void *argument)
{
  (void)argument;

  float real_temp;  /* 定义变量，用于存储当前温度值 */
  float set_temp = SET_TEMP;

  PID_Controller pid;
  PID_Init(&pid, PID_KP, PID_KI, PID_KD, PID_OUT_MAX, PID_OUT_MIN);

  for(;;)
  {
    /* 步骤1：读取两个电位器电压，计算温度 */
    real_temp = get_temp();
    
    /* 步骤2：保存到EEPROM（掉电不丢失） */
    save_temp(real_temp);

    mb_comm_set_probe_real_temp(real_temp);

    float output = PID_Compute(&pid, set_temp, real_temp, PID_DT);
    uint16_t duty = (uint16_t)output;

    PWM_Set_Duty(duty);

    osDelay(PWM_TEMP_CTRL_INTERVAL_MS);
  }
}

/**
 * @note 由胡佳main.c程序移植
 *       丁飞未写完整程序，仅提供函数接口
 * 
 */
void Pwm_Temp_Ctrl_Start()
{
  read_eeprom_data();

  PwmTempCtrlHande = osThreadNew(PwmTempCtrlTask, NULL, &PwmTempCtrlAttr);
}