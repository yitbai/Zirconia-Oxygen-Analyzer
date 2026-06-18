/**
 * @file digital_filter.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 对ads1115电流值进行数字滤波处理
 *        含均值滤波，一阶惯性滤波的函数实现
 * @version 0.1
 * @date 2026-06-18
 * 
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#include "digital_filter.h"

#include <stddef.h>

#define DIGITAL_FILTER_DEFAULT_ALPHA  1.0f

void DigitalFilter_MeanInit(DigitalFilter_Mean_t *filter, float *buffer, uint16_t size)
{
  if (filter == NULL) {
    return;
  }

  filter->buffer = buffer;
  filter->size = size;
  filter->index = 0;
  filter->count = 0;
  filter->sum = 0.0f;

  if (buffer == NULL || size == 0U) {
    filter->buffer = NULL;
    filter->size = 0;
    return;
  }

  for (uint16_t i = 0; i < size; i++) {
    buffer[i] = 0.0f;
  }
}

float DigitalFilter_MeanUpdate(DigitalFilter_Mean_t *filter, float input)
{
  if (filter == NULL || filter->buffer == NULL || filter->size == 0U) {
    return input;
  }

  if (filter->count < filter->size) {
    filter->buffer[filter->index] = input;
    filter->sum += input;
    filter->count++;
  } else {
    filter->sum -= filter->buffer[filter->index];
    filter->buffer[filter->index] = input;
    filter->sum += input;
  }

  filter->index++;
  if (filter->index >= filter->size) {
    filter->index = 0;
  }

  return filter->sum / (float)filter->count;
}

void DigitalFilter_InertiaInit(DigitalFilter_Inertia_t *filter, float alpha)
{
  if (filter == NULL) {
    return;
  }

  if (alpha <= 0.0f || alpha > 1.0f) {
    alpha = DIGITAL_FILTER_DEFAULT_ALPHA;
  }

  filter->alpha = alpha;
  filter->output = 0.0f;
  filter->initialized = false;
}

float DigitalFilter_InertiaUpdate(DigitalFilter_Inertia_t *filter, float input)
{
  if (filter == NULL || filter->alpha <= 0.0f || filter->alpha > 1.0f) {
    return input;
  }

  if (!filter->initialized) {
    filter->output = input;
    filter->initialized = true;
    return filter->output;
  }

  filter->output += filter->alpha * (input - filter->output);

  return filter->output;
}
