## 总览

**临时的调试接口，是阻塞运行的！！！**

```text
App/Inc/debug_uart.h — 声明发送接口
App/Src/debug_uart.c — 实现发送功能并重定向 printf
```

## 实现方法

使用 picolibc，printf 的调用链是 printf → starm_putc → __io_putchar（见 Core/Src/syscalls.c:188）。

在 debug_uart.c 里实现了 __io_putchar，把每个字节通过 huart1(USART1，PA9/PA10，115200) 发出去。

## 外部接口

除了 printf，还提供了两个辅助函数：

```c
Debug_UartSend(data, len);       // 发送一段字节数据
Debug_UartSendStr("hello\r\n");  // 发送字符串
```
# 注意事项

**阻塞运行！仅调试时使用！**

USART1 与 UART 协议接收复用同一个串口，调试输出和命令接收走同一个端口，对串口助手调试没影响。

如果以后用单独的端口输出调试，改 debug_uart.c 里的 DEBUG_UART_HANDLE 即可。

要移除这个临时调试功能：删掉 debug_uart.* 两个文件即可