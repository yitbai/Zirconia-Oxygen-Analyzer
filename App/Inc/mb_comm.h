/**
 * @file mb_comm.h
 * @author yitBai (yit.bai@outout.com)
 * @brief Modbus 通信集中管理模块。负责：
 *        - 从 ADS1115 数据队列读取采样值并同步到保持寄存器
 *              1. 从 adsDataQueueHandle 消息队列获得原始数据
 *              2. 原始数据写入 modbus MB_APP_REG_ADS1115_RAW 寄存器
 *              3. 转化后电流数据写入 MB_APP_REG_ADS1115_MV
 *        - 提供接口供外部任务读写温度/浓度/加热开关等寄存器
 *              1. 探头温度设定值：写
 *              2. 探头实时温度：写
 *              3. 氧浓度：写
 *              3. 开关状态：读
 * @version 0.1
 * @date 2026-06-12
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef MB_COMM_H
#define MB_COMM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 创建 Modbus 通信管理任务。
 *        需在 task_i2c_new() 之后调用（依赖 ADS1115 数据队列）。
 */
void mb_comm_init(void);

/**
 * @brief 设置氧化锆加热探头设定温度寄存器。
 * @param val 温度值（单位由上位机约定）
 */
void mb_comm_set_probe_set_temp(uint16_t val);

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
 * @brief 读取上位机设定的探头目标温度。
 * @return 设定温度值
 */
uint16_t mb_comm_get_probe_set_temp(void);

/**
 * @brief 读取上位机设定的系统加热开关状态。
 * @return 0=关闭, 1=开启
 */
uint16_t mb_comm_get_heating_switch(void);

#ifdef __cplusplus
}
#endif

#endif /* MB_COMM_H */
