/*
 * FreeModbus Libary: STM32F4xx (HAL) RTU Port - Event layer
 *
 * Bare-metal single-slot event queue. eMBPoll() is expected to be called
 * periodically from the main loop (or a FreeRTOS task); the RTU layer never
 * queues more than one pending event at a time, so a single variable is
 * sufficient.
 */

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Static variables ---------------------------------*/
static eMBEventType eQueuedEvent;
static BOOL     xEventInQueue;

/* ----------------------- Start implementation -----------------------------*/
BOOL
xMBPortEventInit( void )
{
    xEventInQueue = FALSE;
    return TRUE;
}

BOOL
xMBPortEventPost( eMBEventType eEvent )
{
    xEventInQueue = TRUE;
    eQueuedEvent = eEvent;
    return TRUE;
}

BOOL
xMBPortEventGet( eMBEventType * eEvent )
{
    BOOL            xEventHappened = FALSE;

    if( xEventInQueue )
    {
        *eEvent = eQueuedEvent;
        xEventInQueue = FALSE;
        xEventHappened = TRUE;
    }
    return xEventHappened;
}

/* ----------------------- Generic port shutdown ----------------------------*/
void
vMBPortClose( void )
{
    xMBPortSerialClose(  );
    xMBPortTimersClose(  );
}
