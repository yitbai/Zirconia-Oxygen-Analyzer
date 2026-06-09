# STM32CubeMX 配置指南 — 氧化锆氧分析仪（FreeRTOS）

芯片：STM32F411RCT6 | 外部晶振：8MHz | 目标主频：100MHz

---

## 1. Project → Project Manager

| 配置项 | 设置值 |
|--------|--------|
| Project Name | ZrO2_Analyzer |
| Toolchain / IDE | 按你的IDE选择（如 MDK-ARM V5 / STM32CubeIDE） |
| MCU Reference | STM32F411RCTx |

**Code Generator 选项卡：**
- Generated files → 勾选 "Generate peripheral initialization as a pair of '.c/.h' files per peripheral"
- 勾选 "Keep User Code" （保护你写的业务代码不被覆盖）

---

## 2. SYS — 系统调试与时基

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Debug | **Serial Wire** | SWD调试（仅用PA13/PA14） |
| Timebase Source | **SysTick** | FreeRTOS 默认使用 SysTick 作为系统时基 |

> ⚠ FreeRTOS v2 配置界面中，Timebase Source 会自动锁定为 SysTick，不要手动改成其他定时器。

---

## 3. RCC — 时钟源配置

| 配置项 | 设置值 |
|--------|--------|
| High Speed Clock (HSE) | **Crystal/Ceramic Resonator** |

这一步会激活 PD0/PD1 引脚连接外部 8MHz 晶振。

---

## 4. Clock Configuration — 时钟树（重要）

在 Clock Configuration 选项卡中按以下顺序设置：

```
Input frequency (HSE) = 8 MHz

PLL Source Mux:      HSE
PLLM:                8        → 8MHz / 8 = 1MHz (VCO输入)
PLLN:                200      → 1MHz × 200 = 200MHz (VCO输出)
PLLCLK → SYSCLK:     /2       → 200MHz / 2 = 100MHz

System Clock Mux:    PLLCLK   → SYSCLK = 100MHz

AHB Prescaler:       /1       → HCLK  = 100MHz
APB1 Prescaler:      /2       → PCLK1 = 50MHz  (APB1最高50MHz)
APB2 Prescaler:      /1       → PCLK2 = 100MHz

APB1 Timer Prescaler: ×2      → TIM时钟 = 100MHz (APB1分频>1时自动×2)
APB2 Timer Prescaler: ×1      → TIM时钟 = 100MHz
```

**最终时钟：**
- SYSCLK = **100 MHz**
- HCLK = 100 MHz
- PCLK1 = 50 MHz（USART2/3、TIM2-5、I2C 所在总线）
- PCLK2 = 100 MHz（USART1、TIM1、ADC 所在总线）
- ADC 时钟 = PCLK2 / 预分频（见下方ADC配置）

> 📌 STM32F411 最高主频 100MHz，APB1 最高 50MHz。

---

## 5. ADC1 — 模数转换器（双通道 DMA 扫描）

打开 **Analog → ADC1**：

**Parameter Settings：**

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Clock Prescaler | **PCLK2 divided by 4** | ADC时钟=25MHz（不超过36MHz上限） |
| Resolution | **12 bits** | 0~4095 |
| Data Alignment | **Right alignment** | |
| Scan Conversion Mode | **Enabled** | 多通道扫描 |
| Continuous Conversion Mode | **Disabled** | 由定时器触发，非连续 |
| Discontinuous Conversion Mode | Disabled | |
| Number Of Conversion | **2** | 两个通道 |
| External Trigger Conversion Source | **Timer 2 Trigger Out event** | TIM2触发采样 |
| External Trigger Conversion Edge | **Rising edge** | |
| DMA Continuous Requests | **Enabled** | DMA循环搬运 |
| End Of Conversion Selection | **End of sequence conversion** | 整个序列结束后产生EOC |

**通道配置（按 Rank 顺序）：**

| Rank | Channel | Sampling Time | 对应引脚 |
|------|---------|---------------|----------|
| 1 | **Channel 0** (IN0) | 480 Cycles | PA0 — 温度反馈 |
| 2 | **Channel 9** (IN9) | 480 Cycles | PB1 — 探头EMF |

> 采样时间选 480 Cycles 以获得最佳精度（对于缓变信号不需要高速采样）。
> 实际采样率 = TIM2 触发频率，建议 100Hz（每10ms采一次）。

**DMA Settings：**
- Add → **ADC1**
- Mode: **Circular**
- Data Width: **Half Word**（16-bit对齐）

**NVIC Settings：**
- 勾选 ADC global interrupt（可选，DMA模式下不必须）

---

## 6. PWM — 4-20mA 电流环控制源

打开 **Timers → TIM3**，将 **Channel 1** 配置为 PWM Generation CH1，对应 **PA6**：

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Clock Source | **Internal Clock** | TIM3时钟 = 100MHz（APB1×2） |
| Channel 1 | **PWM Generation CH1** | PA6 |

**Parameter Settings：**

| 配置项 | 设置值 |
|--------|--------|
| Prescaler (PSC) | **99** |
| Counter Period (ARR) | **999** |
| Pulse (CH1) | **0** |
| auto-reload preload | **Enable** |

> 该 PWM 不作为最终模拟量输出，而是作为 4-20mA 电流环控制源。PWM 先经 RC 低通滤波，再送入外部 V-I 转换电路。

> 建议 PWM 频率保持 1kHz，RC 低通时间常数取 100ms 左右，便于得到稳定控制电压。

---

## 7. TIM1 — 加热器 PWM（高级定时器）

打开 **Timers → TIM1**：

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Clock Source | **Internal Clock** | TIM1时钟 = 100MHz（APB2） |
| Channel 1 | **PWM Generation CH1** | PA8 |

**Parameter Settings：**

| 配置项 | 设置值 | 计算 |
|--------|--------|------|
| Prescaler (PSC) | **99** | 100MHz / (99+1) = 1MHz 计数频率 |
| Counter Mode | Up | |
| Counter Period (ARR) | **999** | 1MHz / (999+1) = **1kHz PWM频率** |
| Pulse (CH1) | **0** | 初始占空比0%，运行时动态修改 |
| CH1 Polarity | High | |
| CH1 Fast Mode | Disabled | |
| auto-reload preload | **Enable** | 缓冲ARR，修改时不立即生效 |

> 分辨率 = 1000级（0~999），即约 10-bit 分辨率。如需更精细可增大ARR，但PWM频率会降低。
> 
> 可选：在 Break and Dead Time 中配置死区（如果驱动H桥电路）。

**NVIC：** 勾选 TIM1 Update interrupt and TIM1 Capture Compare interrupt（如果用中断方式更新PWM）。

---

## 8. TIM3 — 模拟温度 PWM

打开 **Timers → TIM3**：

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Clock Source | **Internal Clock** | TIM3时钟 = 100MHz（APB1×2） |
| Channel 2 | **PWM Generation CH2** | PA7 |

**Parameter Settings：**

| 配置项 | 设置值 | 计算 |
|--------|--------|------|
| Prescaler (PSC) | **99** | 100MHz / (99+1) = 1MHz |
| Counter Period (ARR) | **999** | 1kHz PWM（与TIM1一致） |
| Pulse (CH2) | **0** | 初始占空比0% |
| auto-reload preload | **Enable** | |

> PA7的PWM输出 → RC低通滤波器（10KΩ+10μF）→ PA0(ADC_IN0) 作为温度反馈。

---

## 9. TIM2 — ADC 采样触发源

打开 **Timers → TIM2**：

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Clock Source | **Internal Clock** | TIM2时钟 = 100MHz（APB1×2） |
| Trigger Out (TRGO) | **Update Event** | 每次计数器溢出产生触发 |

**Parameter Settings：**

| 配置项 | 设置值 | 计算 |
|--------|--------|------|
| Prescaler (PSC) | **9999** | 100MHz / (9999+1) = 10kHz |
| Counter Period (ARR) | **99** | 10kHz / (99+1) = **100Hz（10ms/次）** |

> ADC 采样率 = 100Hz，即每10ms采样一组（温度+探头），对PID控制回路来说足够快。

---

## 10. USART1 — 上位机通信

打开 **Connectivity → USART1**：

| 配置项 | 设置值 |
|--------|--------|
| Mode | **Asynchronous** |
| Baud Rate | **115200** |
| Word Length | 8 Bits |
| Parity | None |
| Stop Bits | 1 |
| Hardware Flow Control | Disable |

**DMA Settings（推荐）：**
- Add → USART1_RX（Mode: Circular, Data Width: Byte）
- Add → USART1_TX（Mode: Normal, Data Width: Byte）

**NVIC Settings：**
- 勾选 USART1 global interrupt

> USART1 在 PA9(TX) / PA10(RX)，通过板载 USB 转串口芯片连接PC。

---

## 11. GPIO — 引脚初始化

打开 **System Core → GPIO**，配置以下辅助引脚：

| 引脚 | 用途 | GPIO Mode | Pull | 初始电平 |
|------|------|-----------|------|----------|
| PC0 | LED0 状态指示 | GPIO_Output | No pull | High (灭) |
| PC1 | LED1 状态指示 | GPIO_Output | No pull | High (灭) |
| PC2 | LED2 状态指示 | GPIO_Output | No pull | High (灭) |
| PC3 | LED3 状态指示 | GPIO_Output | No pull | High (灭) |
| PC8 | KEY0 | GPIO_Input | Pull-up | — |
| PC9 | KEY1 | GPIO_Input | Pull-up | — |
| PD2 | KEY2 | GPIO_Input | Pull-up | — |
| PA0 | WK_UP（ADC复用时无效） | — | — | — |

> LED共阳接法，输出Low点亮。可用LED闪烁表示系统运行状态。
> 按键可用于调试：KEY0 = 提高设定温度，KEY1 = 降低设定温度，KEY2 = 切换模式。

---

## 12. Middleware → FREERTOS — 实时操作系统

打开 **Middleware → FREERTOS**：

**General Settings：**

| 配置项 | 设置值 | 说明 |
|--------|--------|------|
| Interface | **CMSIS_V2** | 推荐CMSIS-RTOS V2 API |
| Heap Size | **0x2000** (8KB) | 任务栈+动态分配 |
| Timer Task Priority | **osPriorityNormal** | |
| Timer Task Stack Size | **256** words (1KB) | |

**Tasks（在 Tasks and Queues 选项卡中添加）：**

| 任务名 | 优先级 | 栈大小 | 入口函数 | 说明 |
|--------|--------|--------|----------|------|
| **Task_ADC** | osPriorityAboveNormal | 256 words | ADC采样任务 | 等待DMA完成信号，读取ADC数据 |
| **Task_PID** | osPriorityHigh | 512 words | Fuzzy-PID控制 | 温度闭环控制，计算PWM占空比 |
| **Task_Comm** | osPriorityNormal | 256 words | 上位机通信 | 处理USART收发，协议解析 |
| **Task_Output** | osPriorityNormal | 256 words | 电流环输出 | 更新PWM占空比，驱动4-20mA控制源 |

> 📌 Task_PID 优先级最高，确保控温算法及时执行。栈大小512 words = 2KB，因为模糊推理和浮点运算比较吃栈。

**Queues（消息队列）：**

| 队列名 | 长度 | 元素大小 | 说明 |
|--------|------|----------|------|
| **Queue_ADCData** | 4 | 8 bytes (两个uint16 + 时间戳) | ADC采样结果 → PID任务 |
| **Queue_O2Result** | 2 | 4 bytes (float) | 氧含量计算结果 → 通信任务 & 输出任务 |
| **Queue_Cmd** | 4 | 16 bytes (命令结构体) | 上位机指令 → PID任务（如修改设定温度） |

**Semaphores（信号量）：**

| 信号量名 | 类型 | 说明 |
|----------|------|------|
| **Sem_DMA_Complete** | Binary | ADC DMA传输完成中断释放，Task_ADC等待 |

**Software Timers（可选）：**

| 定时器名 | 类型 | 周期 | 说明 |
|----------|------|------|------|
| **Tim_Heartbeat** | Periodic | 1000ms | LED心跳闪烁 |
| **Tim_Watchdog** | Periodic | 5000ms | 软件看门狗喂狗 |

---

## 13. NVIC — 中断优先级分组

在 **System Core → NVIC** 中设置：

| 配置项 | 设置值 |
|--------|--------|
| Priority Group | **4 bits for pre-emption priority, 0 bits for subpriority** |

**各中断优先级分配原则：**（数字越小优先级越高）

| 中断源 | Pre-emption Priority | 说明 |
|--------|---------------------|------|
| DMA2_Stream0 (ADC1) | **0** | 最高：ADC数据搬运 |
| TIM1 Update | **1** | PWM更新 |
| USART1 | **2** | 串口收发 |
| TIM2 | **3** | ADC采样触发 |
| PendSV (FreeRTOS) | **15** | 最低（FreeRTOS要求） |
| SysTick (FreeRTOS) | **15** | 最低（FreeRTOS要求） |

> ⚠ **关键：** FreeRTOS 要求 PendSV 和 SysTick 的中断优先级必须设为最低（数值最大）。CubeMX 的 FreeRTOS 中间件会自动设置这两项，你只需确保其他外设中断优先级不要设为 15。
> 
> 同时注意：在 Cortex-M4 上使用 FreeRTOS 时，**只有 pre-emption priority 低于 `configMAX_SYSCALL_INTERRUPT_PRIORITY` 的中断才能调用 FreeRTOS API**。建议设为 5 或更大的数字（优先级更低）。

---

## 14. 引脚分配总览（CubeMX Pinout View 对照）

```
PA0  ─── ADC1_IN0          (温度反馈)         ← RC滤波输入
PA1  ─── GPIO_Analog       (滤波后电压回读,可选)
PA6  ─── TIM3_CH1          (4-20mA控制源)       → RC滤波 → V-I转换电路
PA7  ─── TIM3_CH2          (模拟温度PWM)       → RC滤波 → PA0
PA8  ─── TIM1_CH1          (加热器PWM)         → LED / MOSFET驱动
PA9  ─── USART1_TX         (上位机通信)        → 板载USB转串口
PA10 ─── USART1_RX         (上位机通信)        ← 板载USB转串口
PB1  ─── ADC1_IN9          (探头EMF信号)       ← 板载VR1电位器
PC0  ─── GPIO_Output LED0  (系统运行指示)
PC1  ─── GPIO_Output LED1  (PID运行指示)
PC2  ─── GPIO_Output LED2  (通信指示)
PC3  ─── GPIO_Output LED3  (报警指示)
PC8  ─── GPIO_Input KEY0   (温度+)
PC9  ─── GPIO_Input KEY1   (温度-)
PD2  ─── GPIO_Input KEY2   (模式切换)
```

**跳线连接（硬件）：**
```
PA7 ──→ [10KΩ] ──┬──→ PA0    (模拟温度反馈)
                  │
               [10μF]
                  │
                 GND
```

---

## 15. 生成代码后的关键补充

CubeMX 生成代码后，以下位置需要手动补充：

**adc.c（HAL_ADC_MspInit 附近或生成后初始化函数中）：**
```c
// 启动ADC DMA循环采集
HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_buf, 2);
// 启动TIM2触发ADC
HAL_TIM_Base_Start(&htim2);
```

**tim.c（初始化后启动PWM）：**
```c
// 启动TIM1 CH1 PWM（加热器）
HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
// 启动TIM3 CH2 PWM（模拟温度）
HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
```

**tim.c（初始化后设置电流环控制源）：**
```c
HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0); // 初始占空比0
```

**stm32f4xx_hal_adc.c（DMA中断回调）：**
```c
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    // adc_buf[0] = PA0温度, adc_buf[1] = PB1探头
    osSemaphoreRelease(Sem_DMA_Complete);  // 通知Task_ADC
}
```

**freertos.c（任务入口模板已由CubeMX生成，填充业务逻辑）：**
```c
void StartTask_ADC(void *argument) {
    for(;;) {
        osSemaphoreAcquire(Sem_DMA_Complete, osWaitForever);
        // 处理 adc_buf 数据，发送到 Queue_ADCData
        ADC_Data_t data = { .temp_raw = adc_buf[0], .probe_raw = adc_buf[1] };
        osMessageQueuePut(Queue_ADCData, &data, 0, 0);
    }
}

void StartTask_PID(void *argument) {
    for(;;) {
        ADC_Data_t data;
        if (osMessageQueueGet(Queue_ADCData, &data, NULL, osWaitForever) == osOK) {
            // 模糊PID计算 → 更新TIM1占空比 和 TIM3占空比
            float temp = ADC_to_Temperature(data.temp_raw);
            float pwm = FuzzyPID_Calculate(setpoint_temp, temp);
            Set_Heater_PWM(pwm);       // TIM1_CH1
            Set_SimTemp_PWM(pwm);      // TIM3_CH2 (模拟温度)
            Set_CurrentLoop_PWM(pwm);  // TIM3_CH1 (4-20mA控制源)
            
            // 计算氧含量
            float o2 = Nernst_Calculate(data.probe_raw, temp);
            osMessageQueuePut(Queue_O2Result, &o2, 0, 0);
        }
    }
}
```

---

## 16. 常见踩坑点

1. **ADC + DMA + TIM触发**：必须按照 "先Start_DMA → 再Start_TIM" 的顺序，否则DMA不会启动。

2. **FreeRTOS 中断优先级**：所有调用 FreeRTOS API（如 osSemaphoreRelease）的中断回调，其 pre-emption priority 必须 ≥ `configMAX_SYSCALL_INTERRUPT_PRIORITY`（默认=5）。如果DMA中断优先级设为0~4，在中断中调用API会导致 HardFault。

3. **HAL_TIM_PWM_Start 不会自动使能TIM计数器**：如果PWM无输出，检查是否需要额外调用 `HAL_TIM_Base_Start()` 或确认 `MOE`（主输出使能）位已置位（TIM1高级定时器需要）。

4. **4-20mA 电流环**：PWM 只是控制源，最终电流输出取决于 RC 滤波、V-I 转换电路以及采样电阻匹配，调试时优先测量滤波后电压。

5. **PA0 的 WK_UP 按键**：正常使用时KEY_UP弹起状态，PA0作为ADC输入无影响。但如果按键被按下，PA0会被拉到VCC3.3，ADC读数会跳变为4095。

6. **浮点运算**：STM32F411有硬件FPU（单精度），在CubeMX的 Cortex_M4 设置中确保 FPU 已使能（MPU/PCB 配置区域），并在编译器选项中添加 `-mfloat-abi=hard -mfpu=fpv4-sp-d16`。
