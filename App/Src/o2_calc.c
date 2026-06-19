/**
 * @file o2_sensor.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 基于能斯特方程的氧化锆氧气浓度计算。
 *        E = (RT / nF) * ln(C_O2_ref / C_O2_sample)
 *        反解：C_O2 = C_O2_ref * exp(-E * n * F / (R * T))
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 */

#include "o2_calc.h"
#include <math.h>

#define R_CONST      8.314f
#define N_CONST      4.0f
#define F_CONST      96485.0f
#define O2_REF_FRAC  0.206f

float O2_Calculate(float emf_v, float temp_c)
{
    emf_v = emf_v/100.0f;

    float temp_k = temp_c + 273.15f;

    if (temp_k < 1.0f) {
        return -1.0f;
    }

    float exponent = -emf_v * N_CONST * F_CONST / (R_CONST * temp_k);

    if (exponent > 50.0f || exponent < -50.0f) {
        return -1.0f;
    }

    float o2_frac = O2_REF_FRAC * expf(exponent);

    return o2_frac * 10.0f;
}
