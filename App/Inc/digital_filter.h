/**
 * @file digital_filter.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 对ads1115电流值进行数字滤波处理
 *        含均值滤波，一阶惯性滤波的函数实现
 * @version 0.1
 * @date 2026-06-18
 * 
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#ifndef DIGITAL_FILTER_H_
#define DIGITAL_FILTER_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief 浮点滑动平均滤波器状态
 */
typedef struct {
  float *buffer;
  uint16_t size;
  uint16_t index;
  uint16_t count;
  float sum;
} DigitalFilter_Mean_t;

/**
 * @brief 浮点一阶惯性滤波器状态
 */
typedef struct {
  float alpha;
  float output;
  bool initialized;
} DigitalFilter_Inertia_t;

/**
 * @brief 初始化滑动平均滤波器
 * @param filter 滤波器状态
 * @param buffer 调用者提供的样本缓存
 * @param size 缓存长度
 */
void DigitalFilter_MeanInit(DigitalFilter_Mean_t *filter, float *buffer, uint16_t size);

/**
 * @brief 更新滑动平均滤波器
 * @param filter 滤波器状态
 * @param input 输入样本
 * @return float 滤波输出；未正确配置时返回 input
 */
float DigitalFilter_MeanUpdate(DigitalFilter_Mean_t *filter, float input);

/**
 * @brief 初始化一阶惯性滤波器
 * @param filter 滤波器状态
 * @param alpha 滤波系数，范围 0.0f < alpha <= 1.0f
 */
void DigitalFilter_InertiaInit(DigitalFilter_Inertia_t *filter, float alpha);

/**
 * @brief 更新一阶惯性滤波器
 * @param filter 滤波器状态
 * @param input 输入样本
 * @return float 滤波输出；未正确配置时返回 input
 */
float DigitalFilter_InertiaUpdate(DigitalFilter_Inertia_t *filter, float input);

#endif // DIGITAL_FILTER_H_
