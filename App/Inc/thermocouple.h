/**
 * @file thermocouple.h
 * @author 胡佳
 * @brief 
 * @version 0.1
 * @date 2026-06-12
 * 
 * 
 */

#ifndef THERMOCOUPLE_H
#define THERMOCOUPLE_H

#include "stm32f4xx_hal.h"
#include <math.h>

/* NTC参数 */
#define NTC_R25     10000.0f   /* 25℃时NTC电阻 */
#define NTC_B       3950.0f    /* NTC的B值 */
#define R    10000.0f   /* 分压电阻 */
#define V_REF       3.3f       /* 参考电压 */

/* 热电偶参数 */
#define TC_GAIN     100.0f     /* 放大电路倍数 */

float get_temp(void);          /* 获取探头温度，℃ */

#endif
