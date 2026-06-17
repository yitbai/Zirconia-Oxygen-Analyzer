/**
 * @file ads1115.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief ADS1115 驱动实现。基于 I2C2 中断模式收发：
 *        HAL_..._IT 发起传输后任务阻塞在信号量上，传输完成回调（运行于
 *        I2C2 中断）释放信号量，从而把异步传输封装成同步调用接口。
 * @version 0.1
 * @date 2026-06-11
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "ads1115.h"
#include "i2c.h"
#include "cmsis_os2.h"

#define ADS1115_HANDLE      hi2c2
/* 等待一次中断模式传输完成的超时时间（ms） */
#define ADS1115_XFER_TIMEOUT_MS 50

/* 不含 OS 位的基础配置：单端 AIN0 + 单次模式 + 128SPS + 关闭比较器。
 * 增益(PGA)字段由 ADS1115_SetPGA() 写入，默认 ±2.048V。 */
static uint16_t g_config = ADS1115_MUX_AIN0 | ADS1115_PGA_2_048 |
                           ADS1115_MODE_SINGLE | ADS1115_DR_128SPS |
                           ADS1115_COMP_QUE_DISABLE;

/* 当前增益对应的满量程电压（V），用于原始值到电压的换算 */
static float g_full_scale = 2.048f;

/* 传输完成同步信号量（二值），由 I2C 完成/错误回调释放 */
static osSemaphoreId_t g_xfer_sem = NULL;

/* I2C2 总线互斥锁，保护 ADS1115 与 OLED 共享总线 */
osMutexId_t i2c2_mutex = NULL;

/**
 * @brief 阻塞等待一次中断模式传输完成
 * @return 1 成功，0 超时
 */
static int ADS1115_WaitXfer(void)
{
    return (osSemaphoreAcquire(g_xfer_sem, ADS1115_XFER_TIMEOUT_MS) == osOK) ? 1 : 0;
}

void ADS1115_Init(void)
{
    if (g_xfer_sem == NULL) {
        g_xfer_sem = osSemaphoreNew(1, 0, NULL);
    }
    if (i2c2_mutex == NULL) {
        i2c2_mutex = osMutexNew(NULL);
    }

    /* 注意：实际写配置寄存器（含阻塞式 I2C 传输 + 信号量等待）必须在调度器
     * 启动后、于任务上下文中通过 ADS1115_SetPGA() 完成，不能在此处调用，
     * 否则会在 osKernelStart() 之前阻塞导致 HardFault。 */
}

void ADS1115_SetPGA(ADS1115_PGA_t pga)
{
    /* 更新配置中的 PGA 字段（bit[11:9]），其余位保持不变。 */
    g_config = (g_config & ~0x0E00) | (uint16_t)pga;

    switch (pga) {
    case ADS1115_PGA_6_144: g_full_scale = 6.144f; break;
    case ADS1115_PGA_4_096: g_full_scale = 4.096f; break;
    case ADS1115_PGA_2_048: g_full_scale = 2.048f; break;
    case ADS1115_PGA_1_024: g_full_scale = 1.024f; break;
    case ADS1115_PGA_0_512: g_full_scale = 0.512f; break;
    case ADS1115_PGA_0_256: g_full_scale = 0.256f; break;
    default:                g_full_scale = 2.048f; break;
    }

    /* 寄存器为大端：高字节在前。 */
    uint8_t buf[2] = { (uint8_t)(g_config >> 8), (uint8_t)(g_config & 0xFF) };

    osMutexAcquire(i2c2_mutex, osWaitForever);
    if (HAL_I2C_Mem_Write_IT(&ADS1115_HANDLE, ADS1115_ADDR, ADS1115_REG_CONFIG,
                             I2C_MEMADD_SIZE_8BIT, buf, sizeof(buf)) == HAL_OK) {
        (void)ADS1115_WaitXfer();
    }
    osMutexRelease(i2c2_mutex);
}

void ADS1115_StartMeasure(void)
{
    /* 置 OS 位启动一次单次转换，其余配置沿用 g_config。 */
    uint16_t cfg = g_config | ADS1115_OS_SINGLE;
    uint8_t buf[2] = { (uint8_t)(cfg >> 8), (uint8_t)(cfg & 0xFF) };

    osMutexAcquire(i2c2_mutex, osWaitForever);
    if (HAL_I2C_Mem_Write_IT(&ADS1115_HANDLE, ADS1115_ADDR, ADS1115_REG_CONFIG,
                             I2C_MEMADD_SIZE_8BIT, buf, sizeof(buf)) == HAL_OK) {
        (void)ADS1115_WaitXfer();
    }
    osMutexRelease(i2c2_mutex);
}

int16_t ADS1115_ReadConversion(void)
{
    uint8_t buf[2] = { 0 };

    osMutexAcquire(i2c2_mutex, osWaitForever);
    if (HAL_I2C_Mem_Read_IT(&ADS1115_HANDLE, ADS1115_ADDR, ADS1115_REG_CONVERSION,
                            I2C_MEMADD_SIZE_8BIT, buf, sizeof(buf)) == HAL_OK) {
        if (!ADS1115_WaitXfer()) {
            osMutexRelease(i2c2_mutex);
            return 0; /* 超时，返回 0 */
        }
    }
    osMutexRelease(i2c2_mutex);

    return (int16_t)(((uint16_t)buf[0] << 8) | buf[1]);
}

float ADS1115_RawToVoltage(int16_t raw)
{
    /* 满量程对应 ±32768 个 LSB。 */
    return (float)raw * g_full_scale / 32768.0f;
}

/* ----------------------- HAL I2C 中断完成/错误回调 -------------------------
 * 运行于 I2C2_EV/ER 中断（优先级 5 == configMAX_SYSCALL_INTERRUPT_PRIORITY，
 * 允许调用 osSemaphoreRelease 的 FromISR 实现）。I2C2 由 ADS1115 与 OLED
 * 共享，通过 i2c2_mutex 互斥保护。 */
void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == ADS1115_HANDLE.Instance) {
        (void)osSemaphoreRelease(g_xfer_sem);
    }
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == ADS1115_HANDLE.Instance) {
        (void)osSemaphoreRelease(g_xfer_sem);
    }
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    /* 出错时也释放信号量，避免调用方一直阻塞到超时。 */
    if (hi2c->Instance == ADS1115_HANDLE.Instance) {
        (void)osSemaphoreRelease(g_xfer_sem);
    }
}
