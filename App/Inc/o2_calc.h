/**
 * @file o2_cacl.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 基于能斯特方程的氧化锆氧气浓度计算模块。
 * @version 0.1
 * @date 2026-06-12
 *       2026-06-19 修改文件名为 o2_calc
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 */

#ifndef O2_SENSOR_H
#define O2_SENSOR_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 根据能斯特方程计算氧气浓度。
 *
 * @param emf_v  氧化锆传感器 EMF 电压，单位 V
 * @param temp_c 探头温度，单位 ℃
 * @return 氧气浓度百分比 (0~100)，异常时返回 -1.0f
 */
float O2_Calculate(float emf_v, float temp_c);

#ifdef __cplusplus
}
#endif

#endif /* O2_SENSOR_H */
