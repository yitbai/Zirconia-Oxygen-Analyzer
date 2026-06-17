/**
 * @file plc_out_app.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 
 * @version 0.1
 * @date 2026-06-17
 * 
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#include "cmsis_os2.h"
#include "user_app.h"
#include <stdio.h>

#define OUTPUT_INTERVAL_TIME_MS     100

/* ---------- Task ---------------- */

osThreadId_t PlcOutputHandle = NULL;

osThreadAttr_t PlcOutputAttr = {
  .name = "PLC Output",
  .stack_size = 256 * 2,
  .priority = PLC_OUTPUT_PRIORITY,
};

void PlcOutputTask(void *argument)
{
  (void)argument;
  
  //ZRO2_Msg_t msg;
  osStatus_t status;

  for(;;)
  {
    //status = osMessageQueueGet(ZRO2_PlcQueueHandle, &msg, NULL, 100);

    if (status == osOK)
    {
      //TLC5615_WriteCode((uint16_t)msg.current);
    }
    osDelay(OUTPUT_INTERVAL_TIME_MS);
  }
}

void PlcOutputStart()
{
  TLC5615_Init();
  osThreadNew(PlcOutputTask, NULL, &PlcOutputAttr);
}