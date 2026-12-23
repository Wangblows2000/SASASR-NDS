#include <nitro/types.h>
#include "w49/tick.h"

void OSi_EnterTimerCallback(u32 idx, void (*func)(void), u32 arg);

#pragma thumb on

void OSi_CountUpTick(void) {
    OSi_UseTick.tick++;
    if (OSi_UseTick.needReset) {
        *(volatile u16 *)0x04000102 = 0;
        *(volatile u16 *)0x04000100 = 0;
        *(volatile u16 *)0x04000102 = 0xc1;
        OSi_UseTick.needReset = FALSE;
    }
    OSi_EnterTimerCallback(0, OSi_CountUpTick, 0);
}

#pragma thumb reset
