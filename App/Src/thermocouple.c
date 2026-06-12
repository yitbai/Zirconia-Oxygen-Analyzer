/**
 * @file thermocouple.c
 * @author 胡佳
 * @brief 
 * @version 0.1
 * @date 2026-06-12
 * 
 */

#include "thermocouple.h"

extern ADC_HandleTypeDef hadc1;

/* 读ADC，返回0~4095的值 */
static uint16_t read_adc(uint32_t ch)
{
    ADC_ChannelConfTypeDef s = {0};
    s.Channel = ch;
    s.Rank = 1;
    s.SamplingTime = ADC_SAMPLETIME_480CYCLES;
    HAL_ADC_ConfigChannel(&hadc1, &s);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 10);
    return HAL_ADC_GetValue(&hadc1);
}

/* 获取冷端温度 */
static float get_cold_temp(void)
{
    uint16_t adc = read_adc(ADC_CHANNEL_0);          /* PA0 读NTC的数字量电压 */
    float v = (adc * V_REF) / 4095.0f;               /* 数字量电压转模拟量电压 */
    float r = (v * R) / (V_REF - v);          /* 算NTC电阻 */
    float t = 1.0f / (1.0f/298.15f + log(r/NTC_R25)/NTC_B);  /* 电阻转温度 */
    return t - 273.15f;                              /* 返回℃ */
}

/* 获取热电偶温差 */
static float get_tc_temp(void)
{
    uint16_t adc = read_adc(ADC_CHANNEL_1);          /* PA1 读热电偶的数字量电压差 */
    float v = (adc * V_REF) / 4095.0f;               /* 数字量电压差转模拟量电压差 */
    float mv = v / TC_GAIN * 1000.0f;                /* 除以放大倍数，转mV */

    /* K型热电偶：电压差（mV）转温差（℃） */
    return mv * 25.0f;                               /* 1mV ≈ 25℃ */
}

/* 获取探头温度 = 温差 + 冷端温度 */
float get_temp(void)
{
    float cold = get_cold_temp();    /* 冷端温度 */
    float diff = get_tc_temp();      /* 热电偶温差 */
    return cold + diff;              /* 探头实际温度 */
}
