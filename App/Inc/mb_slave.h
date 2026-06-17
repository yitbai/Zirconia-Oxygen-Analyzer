/**
 * @file mb_slave.h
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
 *       2026-06-16 v0.2 更名mb_slave.h重构为接口层
 *                       将对特定寄存器的读写接口移动至此
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef MODBUS_APP_H
#define MODBUS_APP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ----------------------- 从站参数配置 -------------------------------------*/
#define MB_APP_SLAVE_ADDRESS   ( 0x01 )    /*!< 本机从站地址 */
#define MB_APP_BAUDRATE        ( 9600 )    /*!< 串口波特率 */
/* 校验方式：MB_PAR_NONE / MB_PAR_ODD / MB_PAR_EVEN（见 mbport.h） */
#define MB_APP_PARITY          MB_PAR_NONE

/* 保持寄存器：起始地址(从 0 开始的 PDU 地址)与数量 */
#define MB_APP_REG_HOLDING_START   ( 0x0000 )
#define MB_APP_REG_HOLDING_NREGS   ( 100 )

/* ----------------------- 保持寄存器映射 -----------------------------------*/
/* 下标即 MB_App_Get/SetHolding() 的 index；上位机 PDU 地址 = index + 1。 */
#define MB_APP_REG_ADS1115_RAW      ( 0 )   /*!< ADS1115 原始转换值(有符号16位) */
#define MB_APP_REG_ADS1115_MV       ( 1 )   /*!< ADS1115 电压，单位 mV(有符号16位) */
#define MB_APP_REG_PROBE_SET_TEMP   ( 2 )   /*!< 氧化锆加热探头设定温度 */
#define MB_APP_REG_PROBE_REAL_TEMP  ( 3 )   /*!< 氧化锆加热探头实时温度 */
#define MB_APP_REG_O2_CONCENTRATION ( 4 )   /*!< 氧分析仪氧气浓度 */
#define MB_APP_REG_HEATING_SWITCH   ( 5 )   /*!< 系统加热开关 (0=关, 1=开) */

/**
 * @brief 初始化并启动 Modbus RTU 从站。
 *        完成 eMBInit() / eMBEnable()，并创建周期轮询任务。
 * @warning 需在 osKernelInitialize() 之后、osKernelStart() 之前（或之后）调用。
 *
 * @return 0 成功，非 0 表示初始化失败（返回值为 eMBErrorCode）
 */
int MB_App_Init(void);

/*---------------- Slave 从机的接口 ------------------------*/

/**
 * @brief 读取一个保持寄存器的值（线程安全）。
 *
 * @param index 寄存器下标，范围 [0, MB_APP_REG_HOLDING_NREGS)
 * @return 寄存器当前值；index 越界时返回 0
 */
uint16_t MB_App_GetHolding(uint16_t index);

/**
 * @brief 写入一个保持寄存器的值（线程安全）。
 *
 * @param index 寄存器下标，范围 [0, MB_APP_REG_HOLDING_NREGS)
 * @param value 要写入的值
 */
void MB_App_SetHolding(uint16_t index, uint16_t value);

/**
 * @brief 获取氧化锆加热探头设定温度寄存器。
 * @param val 温度值（单位由上位机约定）
 */
uint16_t mb_comm_get_probe_set_temp(void);

/**
 * @brief 设置氧化锆加热探头实时温度寄存器。
 * @param val 温度值（单位由上位机约定）
 */
void mb_comm_set_probe_real_temp(uint16_t val);

/**
 * @brief 设置氧分析仪氧气浓度寄存器。
 * @param val 浓度值（单位由上位机约定）
 */
void mb_comm_set_o2_concentration(uint16_t val);

/**
 * @brief 读取上位机设定的系统加热开关状态。
 * @return 0=关闭, 1=开启
 */
uint16_t mb_comm_get_heating_switch(void);



#ifdef __cplusplus
}
#endif

#endif /* MODBUS_APP_H */
