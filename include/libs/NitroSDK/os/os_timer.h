#ifndef LIBS_NITROSDK_OS_OS_TIMER_H
#define LIBS_NITROSDK_OS_OS_TIMER_H

#include <nitro/types.h>
#include "base.h"

#define OS_TIMER_CTRL_TICK 0xc1   /* enable, interrupt, prescaler 64 */

#ifdef __cplusplus
extern "C" {
#endif

extern u16 OSi_TimerReserved;

void OSi_SetTimerReserved(u32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_TIMER_H */
