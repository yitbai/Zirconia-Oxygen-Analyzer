# 使用UART通信方案设计

核心是利用 `HAL_UARTEx_ReceiveToIdle_DMA()` 简化工作量，适用于 F4/F7/H7/G4/L4/U5 等系列。

## 工作流程

接收：

```text
USART2(Modbus)
        ↓
HAL_UARTEx_ReceiveToIdle_DMA
        ↓
RxEventCallback
        ↓
StreamBuffer
        ↓
CommTask
        ↓
Modbus解析
        ↓
测量参数更新
```

发送：

```text
SensorTask
DisplayTask
AlarmTask
        ↓
TxQueue
        ↓
UartTxTask
        ↓
HAL_UART_Transmit_DMA
```


## CubeMX 配置

配置 USART1：

1. Mode：Asynchronous
2. Baud Rate：115200
3. 数据格式：8N1

为 USART1_RX 配置 DMA：

1. Mode: Circular
2. Data Width：
3. 开启中断

## 关键操作

### 定义缓冲区

```c
#define UART_RX_SIZE 256

uint8_t uart_rx_buf[UART_RX_SIZE];
```

### 启动接收

```c
HAL_UARTEx_ReceiveToIdle_DMA(
    &huart1,
    uart_rx_buf,
    UART_RX_SIZE
);
```

### 回调函数

```c
void HAL_UARTEx_RxEventCallback(
    UART_HandleTypeDef *huart,
    uint16_t Size)
{
}
```

