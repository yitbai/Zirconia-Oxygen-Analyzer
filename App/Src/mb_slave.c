/**
 * @file mb_slave.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 基于 FreeModbus(RTU) 的从站应用封装，使用 USART1 收发。
 *        对外提供保持寄存器(Holding Register)的读写访问
 *        MB_App_Init 启用一个独立的FreeRTOS 任务周期性调用 eMBPoll() 处理协议栈。
 *         
 *        定义了供上位机读写的保持寄存器
 *        对外提供了读写这些寄存器的使用方法
 *
 * @version 0.2.1
 * @date 2026-06-11
 *       2026-06-16 v0.2 更名mb_slave.c重构为接口层
 *                       将对特定寄存器的读写接口移动至此
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "mb_slave.h"

#include "mb.h"
#include "mbport.h"
#include "cmsis_os2.h"

/* ----------------------- 寄存器存储 ---------------------------------------*/
/* Modbus 协议地址从 1 开始，内部数组下标从 0 开始：
 * PDU 地址 N  ->  数组下标 (N - (MB_APP_REG_HOLDING_START + 1)) */
static uint16_t usRegHolding[MB_APP_REG_HOLDING_NREGS];

/* ----------------------- 轮询任务 -----------------------------------------*/
static osThreadId_t mbPollTaskHandle = NULL;

static const osThreadAttr_t mbPollTaskAttr = {
    .name = "Modbus Poll Task",
    .priority = osPriorityNormal,
    .stack_size = 256 * 4 /* 256 words (1 KB) */
};

static void task_modbus_poll_run(void *argument)
{
    (void)argument;
    for (;;) {
        /* eMBPoll() 处理事件队列；事件由串口/定时器中断投递，
         * 此处用较短延时让出 CPU 即可，不会丢帧。 */
        (void)eMBPoll();
        osDelay(1);
    }
}

/* ----------------------- 对外访问接口 -------------------------------------*/
uint16_t MB_App_GetHolding(uint16_t index)
{
    uint16_t value = 0;

    if (index < MB_APP_REG_HOLDING_NREGS) {
        ENTER_CRITICAL_SECTION();
        value = usRegHolding[index];
        EXIT_CRITICAL_SECTION();
    }
    return value;
}

void MB_App_SetHolding(uint16_t index, uint16_t value)
{
    if (index < MB_APP_REG_HOLDING_NREGS) {
        ENTER_CRITICAL_SECTION();
        usRegHolding[index] = value;
        EXIT_CRITICAL_SECTION();
    }
}

/* ----------------------- 初始化 -------------------------------------------*/
int MB_App_Init(void)
{
    eMBErrorCode eStatus;

    /* 端口号参数在 STM32 移植层中被忽略（固定使用 USART1），传 0 即可。 */
    eStatus = eMBInit(MB_RTU, MB_APP_SLAVE_ADDRESS, 0,
                      MB_APP_BAUDRATE, MB_APP_PARITY, 1);
    if (eStatus != MB_ENOERR) {
        return (int)eStatus;
    }

    eStatus = eMBEnable();
    if (eStatus != MB_ENOERR) {
        return (int)eStatus;
    }

    mbPollTaskHandle = osThreadNew(task_modbus_poll_run, NULL, &mbPollTaskAttr);
    if (mbPollTaskHandle == NULL) {
        return (int)MB_EPORTERR;
    }

    return (int)MB_ENOERR;
}

/* ----------------------- 协议栈回调 ---------------------------------------*/
/*
 * 读保持寄存器(0x03) / 写单个(0x06) / 写多个(0x10) 都会进入此回调。
 * Modbus 寄存器为大端：高字节在前。
 */
eMBErrorCode
eMBRegHoldingCB(UCHAR *pucRegBuffer, USHORT usAddress, USHORT usNRegs,
                eMBRegisterMode eMode)
{
    eMBErrorCode eStatus = MB_ENOERR;
    int iRegIndex;

    /* 校验请求范围是否落在本机寄存器区间内。 */
    if ((usAddress >= (MB_APP_REG_HOLDING_START + 1)) &&
        (usAddress + usNRegs <=
         (MB_APP_REG_HOLDING_START + 1 + MB_APP_REG_HOLDING_NREGS))) {
        iRegIndex = (int)(usAddress - (MB_APP_REG_HOLDING_START + 1));

        switch (eMode) {
        /* 读：将寄存器写入应答帧缓冲区。 */
        case MB_REG_READ:
            while (usNRegs > 0) {
                *pucRegBuffer++ = (UCHAR)(usRegHolding[iRegIndex] >> 8);
                *pucRegBuffer++ = (UCHAR)(usRegHolding[iRegIndex] & 0xFF);
                iRegIndex++;
                usNRegs--;
            }
            break;

        /* 写：从请求帧取出数据更新寄存器。 */
        case MB_REG_WRITE:
            while (usNRegs > 0) {
                usRegHolding[iRegIndex] = (uint16_t)(*pucRegBuffer++) << 8;
                usRegHolding[iRegIndex] |= (uint16_t)(*pucRegBuffer++);
                iRegIndex++;
                usNRegs--;
            }
            break;
        }
    } else {
        eStatus = MB_ENOREG;
    }

    return eStatus;
}

/*---------------- Slave 从机的接口 ------------------------*/

uint16_t mb_comm_get_probe_set_temp(void)
{
    return MB_App_GetHolding(MB_APP_REG_PROBE_SET_TEMP);
}

void mb_comm_set_probe_real_temp(uint16_t val)
{
    MB_App_SetHolding(MB_APP_REG_PROBE_REAL_TEMP, val);
}

void mb_comm_set_o2_concentration(uint16_t val)
{
    MB_App_SetHolding(MB_APP_REG_O2_CONCENTRATION, val);
}

uint16_t mb_comm_get_heating_switch(void)
{
    return MB_App_GetHolding(MB_APP_REG_HEATING_SWITCH);
}
