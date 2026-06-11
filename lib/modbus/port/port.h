/*
 * FreeModbus Libary: STM32F4xx (HAL) RTU Port
 *
 * Porting layer base header. Defines the primitive types and the
 * critical-section / extern-"C" helper macros that the protocol stack
 * (mb.c, mbrtu.c, mbutils.c ...) expects to find in "port.h".
 */

#ifndef _PORT_H
#define _PORT_H

#include <assert.h>
#include <inttypes.h>

#include "stm32f4xx_hal.h"

/* ----------------------- Defines ------------------------------------------*/
#define INLINE                      inline
#define PR_BEGIN_EXTERN_C           extern "C" {
#define PR_END_EXTERN_C             }

#define ENTER_CRITICAL_SECTION( )   vMBPortEnterCritical( )
#define EXIT_CRITICAL_SECTION( )    vMBPortExitCritical( )

#ifndef TRUE
#define TRUE                        ( 1 )
#endif
#ifndef FALSE
#define FALSE                       ( 0 )
#endif

/* ----------------------- Type definitions ---------------------------------*/
typedef uint8_t     BOOL;

typedef unsigned char UCHAR;
typedef char        CHAR;

typedef uint16_t    USHORT;
typedef int16_t     SHORT;

typedef uint32_t    ULONG;
typedef int32_t     LONG;

/* ----------------------- Critical section ---------------------------------*/
void            vMBPortEnterCritical( void );
void            vMBPortExitCritical( void );

/* ----------------------- Serial ISR entry point ---------------------------*/
/* Called from USART1_IRQHandler() (see Core/Src/stm32f4xx_it.c). */
void            vMBPortSerialIRQHandler( void );

#endif
