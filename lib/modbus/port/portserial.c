/*
 * FreeModbus Libary: STM32F4xx (HAL) RTU Port - Serial layer
 *
 * Maps the FreeModbus byte-level serial interface onto USART1 (PA9/PA10),
 * which is configured by CubeMX in Core/Src/usart.c (huart1). FreeModbus
 * drives the UART one byte at a time through the RXNE / TXE interrupts;
 * the DMA streams linked to huart1 by CubeMX are left idle.
 */

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"
#include "usart.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Critical section ---------------------------------*/
static volatile uint32_t ulCriticalNesting = 0;

void
vMBPortEnterCritical( void )
{
    __disable_irq(  );
    ulCriticalNesting++;
}

void
vMBPortExitCritical( void )
{
    if( ulCriticalNesting > 0 )
    {
        ulCriticalNesting--;
        if( ulCriticalNesting == 0 )
        {
            __enable_irq(  );
        }
    }
}

/* ----------------------- Start implementation -----------------------------*/
BOOL
xMBPortSerialInit( UCHAR ucPORT, ULONG ulBaudRate, UCHAR ucDataBits,
                   eMBParity eParity, UCHAR ucStopBits )
{
    /* USART1 is fixed for this port; ucPORT and ucDataBits (RTU is always
     * 8 data bits) are accepted only for API compatibility. */
    ( void )ucPORT;
    ( void )ucDataBits;

    huart1.Instance = USART1;
    huart1.Init.BaudRate = ulBaudRate;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    huart1.Init.StopBits = ( ucStopBits == 2 ) ? UART_STOPBITS_2 : UART_STOPBITS_1;

    switch ( eParity )
    {
    case MB_PAR_ODD:
        huart1.Init.Parity = UART_PARITY_ODD;
        /* 8 data bits + 1 parity bit -> 9 bit word length. */
        huart1.Init.WordLength = UART_WORDLENGTH_9B;
        break;
    case MB_PAR_EVEN:
        huart1.Init.Parity = UART_PARITY_EVEN;
        huart1.Init.WordLength = UART_WORDLENGTH_9B;
        break;
    default:
        huart1.Init.Parity = UART_PARITY_NONE;
        huart1.Init.WordLength = UART_WORDLENGTH_8B;
        break;
    }

    if( HAL_UART_Init( &huart1 ) != HAL_OK )
    {
        return FALSE;
    }

    /* Keep both the receiver and the transmitter masked until the stack
     * explicitly enables them through vMBPortSerialEnable(). */
    __HAL_UART_DISABLE_IT( &huart1, UART_IT_RXNE );
    __HAL_UART_DISABLE_IT( &huart1, UART_IT_TXE );

    return TRUE;
}

void
vMBPortSerialEnable( BOOL xRxEnable, BOOL xTxEnable )
{
    if( xRxEnable )
    {
        __HAL_UART_ENABLE_IT( &huart1, UART_IT_RXNE );
    }
    else
    {
        __HAL_UART_DISABLE_IT( &huart1, UART_IT_RXNE );
    }

    if( xTxEnable )
    {
        /* Enabling TXE fires the interrupt immediately and the stack
         * starts pushing the response out, byte by byte. */
        __HAL_UART_ENABLE_IT( &huart1, UART_IT_TXE );
    }
    else
    {
        __HAL_UART_DISABLE_IT( &huart1, UART_IT_TXE );
    }
}

BOOL
xMBPortSerialGetByte( CHAR * pucByte )
{
    *pucByte = ( CHAR ) ( huart1.Instance->DR & ( uint16_t ) 0x00FF );
    return TRUE;
}

BOOL
xMBPortSerialPutByte( CHAR ucByte )
{
    huart1.Instance->DR = ( uint8_t ) ucByte;
    return TRUE;
}

void
xMBPortSerialClose( void )
{
    __HAL_UART_DISABLE_IT( &huart1, UART_IT_RXNE );
    __HAL_UART_DISABLE_IT( &huart1, UART_IT_TXE );
    ( void )HAL_UART_DeInit( &huart1 );
}

/* ----------------------- Interrupt service routine ------------------------*/
/*
 * Invoked from USART1_IRQHandler() (Core/Src/stm32f4xx_it.c). Because
 * FreeModbus owns USART1 exclusively, the byte received / transmitter empty
 * callbacks are dispatched here directly instead of going through
 * HAL_UART_IRQHandler().
 */
void
vMBPortSerialIRQHandler( void )
{
    /* Clear a pending overrun so the receiver does not stall. On the F4 the
     * ORE flag is cleared by a read of SR followed by a read of DR. */
    if( __HAL_UART_GET_FLAG( &huart1, UART_FLAG_ORE ) != RESET )
    {
        __HAL_UART_CLEAR_OREFLAG( &huart1 );
    }

    if( ( __HAL_UART_GET_FLAG( &huart1, UART_FLAG_RXNE ) != RESET ) &&
        ( __HAL_UART_GET_IT_SOURCE( &huart1, UART_IT_RXNE ) != RESET ) )
    {
        /* The callback calls xMBPortSerialGetByte(), whose read of DR
         * clears the RXNE flag. */
        ( void )pxMBFrameCBByteReceived(  );
    }

    if( ( __HAL_UART_GET_FLAG( &huart1, UART_FLAG_TXE ) != RESET ) &&
        ( __HAL_UART_GET_IT_SOURCE( &huart1, UART_IT_TXE ) != RESET ) )
    {
        /* The callback either pushes the next byte (clearing TXE) or, once
         * the frame is complete, masks TXE via vMBPortSerialEnable(). */
        ( void )pxMBFrameCBTransmitterEmpty(  );
    }
}
