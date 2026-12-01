/**
 * @file mb_app.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 使用 Modbus 与上位机通信。负责：
 *        - 将 ads1115 的采样数据写入保存寄存器
 *            1. 从 ZRO2_QueueHandle 消息队列获得原始数据
 *            2. 原始数据写入 modbus MB_APP_REG_ADS1115_RAW 寄存器
 *            3. 转化后电流数据写入 MB_APP_REG_ADS1115_MV
 *        - 读取上位机的设定数据并写入全局变量
 *            1. 探头温度设定值：读
 *            2. 开关状态：读
 * @version 0.2.1
 * @date 2026-06-12
 *       2026-06-16 v0.2 更名mb_app, 重构为应用层业务实现
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef MB_COMM_H
#define MB_COMM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/// 读取上位机的氧化锆探头设定温度值
extern volatile uint16_t SET_TEMP;
/// 获取上位机的加热指令
extern volatile uint16_t HEAT_ENABLE;

/**
 * @brief 创建 Modbus 通信任务。
 * @warning 注意！！！
 *          需在ZRO2_Sensor_Start后调用，依赖 ZRO2_QueueHandle 数据队列。
 */
void Mb_Comm_Start(void);

#ifdef __cplusplus
}
#endif

#endif /* MB_COMM_H */
