/**
 * @file oled_display.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief OLED显示任务接口
 * @version 0.1
 * @date 2026-06-13
 *
 * @copyright Copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include "cmsis_os.h"

extern osMessageQueueId_t tempQueueHandle;
extern osMessageQueueId_t currQueueHandle;

void OLED_DisplayTask(void *argument);

#endif
