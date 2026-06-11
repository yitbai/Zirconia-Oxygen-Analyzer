/**
 * @file debug_uart.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 临时调试串口发送功能，用于将 printf 重定向到串口，方便在电脑串口助手上查看调试信息。
 *        注意：本文件仅用于调试，发送采用阻塞方式，不影响其他功能模块。
 * @version 0.1
 * @date 2026-06-10
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#ifndef DEBUG_UART_H
#define DEBUG_UART_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 通过调试串口阻塞发送一段数据
 *
 * @param data 要发送的数据指针
 * @param len  要发送的数据长度（字节）
 */
void Debug_UartSend(const uint8_t *data, uint16_t len);

/**
 * @brief 通过调试串口阻塞发送一个以 '\0' 结尾的字符串
 *
 * @param str 要发送的字符串指针
 */
void Debug_UartSendStr(const char *str);

#ifdef __cplusplus
}
#endif

#endif /* DEBUG_UART_H */
