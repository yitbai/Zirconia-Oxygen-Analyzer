/**
 * @file debug_uart.c
 * @author yitBai (yit.bai@outlook.com)
 * @brief 临时调试串口发送功能，将 printf 重定向到串口（USART1）。
 *        本工程使用 picolibc，printf 最终会调用 __io_putchar 逐字节输出，
 *        因此在此处实现 __io_putchar 即可让 printf 的内容通过串口发出。
 *        采用阻塞发送，仅用于调试，方便在电脑串口助手上查看单片机信息。
 * @version 0.1
 * @date 2026-06-10
 *
 * @copyright (c) 2026 YitingBai. Licensed under the MIT License.
 *
 */

#include "debug_uart.h"
#include "usart.h"

#include <string.h>

/// 调试串口句柄（与协议通信复用 USART1）
#define DEBUG_UART_HANDLE   huart1
/// 阻塞发送超时时间（ms）
#define DEBUG_UART_TIMEOUT  100U

void Debug_UartSend(const uint8_t *data, uint16_t len)
{
    if ((data == NULL) || (len == 0U)) {
        return;
    }

    (void)HAL_UART_Transmit(&DEBUG_UART_HANDLE, (uint8_t *)data, len, DEBUG_UART_TIMEOUT);
}

void Debug_UartSendStr(const char *str)
{
    if (str == NULL) {
        return;
    }

    Debug_UartSend((const uint8_t *)str, (uint16_t)strlen(str));
}

/**
 * @brief picolibc / newlib 的字符输出底层接口，printf 通过它逐字节输出。
 *        在此重定向到调试串口，即可让 printf 的内容通过串口发出。
 *
 * @param ch 要输出的字符
 * @return int 返回输出的字符
 */
int __io_putchar(int ch)
{
    uint8_t c = (uint8_t)ch;
    (void)HAL_UART_Transmit(&DEBUG_UART_HANDLE, &c, 1U, DEBUG_UART_TIMEOUT);
    return ch;
}
