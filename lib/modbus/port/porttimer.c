/*
 * FreeModbus Libary: STM32F4xx (HAL) RTU Port - Timer layer
 *
 * Provides the RTU 3.5-character inter-frame timeout using TIM4, which is
 * otherwise unused by the application (TIM1/TIM2/TIM3 are taken). The timer
 * is configured here at run time (clock, NVIC) so no CubeMX / .ioc change is
 * required. Its tick is 50 us, matching the resolution FreeModbus requests.
 */

/* ----------------------- Platform includes --------------------------------*/
#include "port.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- Defines ------------------------------------------*/
/* One timer tick = 50 us  ->  20 kHz counting frequency. */
#define MB_TIMER_TICK_HZ            ( 20000UL )

/* ----------------------- Static variables ---------------------------------*/
static TIM_HandleTypeDef htimModbus;

/* ----------------------- Helpers ------------------------------------------*/
/* Return the clock that feeds the APB1 timers (TIM2..TIM7). When the APB1
 * prescaler is > 1 the timer clock is twice the APB1 peripheral clock. */
static uint32_t
prvulModbusTimerClk( void )
{
    uint32_t ulPclk1 = HAL_RCC_GetPCLK1Freq(  );

    if( ( RCC->CFGR & RCC_CFGR_PPRE1_2 ) != 0U )
    {
        return ulPclk1 * 2U;
    }
    return ulPclk1;
}

/* ----------------------- Start implementation -----------------------------*/
BOOL
xMBPortTimersInit( USHORT usTim1Timerout50us )
{
    uint32_t ulTimerClk = prvulModbusTimerClk(  );

    __HAL_RCC_TIM4_CLK_ENABLE(  );

    htimModbus.Instance = TIM4;
    htimModbus.Init.Prescaler = ( uint32_t ) ( ulTimerClk / MB_TIMER_TICK_HZ ) - 1U;
    htimModbus.Init.CounterMode = TIM_COUNTERMODE_UP;
    htimModbus.Init.Period = ( uint32_t ) usTim1Timerout50us - 1U;
    htimModbus.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htimModbus.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if( HAL_TIM_Base_Init( &htimModbus ) != HAL_OK )
    {
        return FALSE;
    }

    /* Keep the timeout interrupt below the lowest UART priority is not
     * required here; both run at FreeRTOS-safe levels. */
    HAL_NVIC_SetPriority( TIM4_IRQn, 6, 0 );
    HAL_NVIC_EnableIRQ( TIM4_IRQn );

    return TRUE;
}

void
vMBPortTimersEnable( void )
{
    /* Restart the timeout from zero and arm the update interrupt. */
    __HAL_TIM_SET_COUNTER( &htimModbus, 0 );
    __HAL_TIM_CLEAR_FLAG( &htimModbus, TIM_FLAG_UPDATE );
    __HAL_TIM_ENABLE_IT( &htimModbus, TIM_IT_UPDATE );
    __HAL_TIM_ENABLE( &htimModbus );
}

void
vMBPortTimersDisable( void )
{
    __HAL_TIM_DISABLE( &htimModbus );
    __HAL_TIM_DISABLE_IT( &htimModbus, TIM_IT_UPDATE );
    __HAL_TIM_CLEAR_FLAG( &htimModbus, TIM_FLAG_UPDATE );
}

void
vMBPortTimersDelay( USHORT usTimeOutMS )
{
    HAL_Delay( usTimeOutMS );
}

void
xMBPortTimersClose( void )
{
    HAL_NVIC_DisableIRQ( TIM4_IRQn );
    ( void )HAL_TIM_Base_DeInit( &htimModbus );
    __HAL_RCC_TIM4_CLK_DISABLE(  );
}

/* ----------------------- Interrupt service routine ------------------------*/
/* TIM4 is not handled by CubeMX (Core/Src/stm32f4xx_it.c), so the handler is
 * owned entirely by this port. */
void
TIM4_IRQHandler( void )
{
    if( ( __HAL_TIM_GET_FLAG( &htimModbus, TIM_FLAG_UPDATE ) != RESET ) &&
        ( __HAL_TIM_GET_IT_SOURCE( &htimModbus, TIM_IT_UPDATE ) != RESET ) )
    {
        __HAL_TIM_CLEAR_FLAG( &htimModbus, TIM_FLAG_UPDATE );

        /* The timeout is a one-shot: stop the timer before notifying the
         * stack so it does not keep re-firing while the bus is idle. */
        vMBPortTimersDisable(  );
        ( void )pxMBPortCBTimerExpired(  );
    }
}
