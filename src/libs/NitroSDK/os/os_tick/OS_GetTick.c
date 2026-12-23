#include <nitro/types.h>
#include "w49/tick.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);

#pragma thumb on

u64 OS_GetTick(void) {
    volatile u64 tick;
    volatile u16 lo;
    u32 enabled = OS_DisableInterrupts();
    lo = *(volatile u16 *)0x04000100;
    tick = *(volatile u64 *)&OSi_UseTick.tick & 0x0000ffffffffffffULL;
    if ((*(volatile u32 *)0x04000214 & 8) && !(lo & 0x8000)) {
        tick++;
    }
    OS_RestoreInterrupts(enabled);
    return (tick << 16) | lo;
}

#pragma thumb reset
