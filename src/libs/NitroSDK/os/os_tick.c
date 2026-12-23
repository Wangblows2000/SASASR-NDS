#include <nitro/types.h>
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_entropy.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_timer.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on

void OS_InitTick(void) {
    if (*(u16 *)((u8 *)&OSi_UseTick) == 0) {
        *(u16 *)((u8 *)&OSi_UseTick) = 1;
        OSi_SetTimerReserved(0);
        *(u32 *)((u8 *)((u8 *)&OSi_UseTick) + 0x8) = 0;
        *(u32 *)((u8 *)((u8 *)&OSi_UseTick) + 0xc) = 0;
        *(volatile u16 *)0x4000102 = 0;
        *(volatile u16 *)0x4000100 = 0;
        *(volatile u16 *)0x4000102 = 0xc1;
        OS_SetIrqFunction(8, (IrqFn_w48)(u32)OSi_CountUpTick);
        OS_EnableIrqMask(8);
        *(u32 *)((u8 *)((u8 *)&OSi_UseTick) + 0x4) = 0;
    }
}

s32 OS_IsTickAvailable(void) {
    return *(u16 *)((u8 *)&OSi_UseTick);
}

void OSi_CountUpTick(void) {
    OSi_UseTick.OSi_TickCounter++;
    if (OSi_UseTick.OSi_NeedResetTimer) {
        *(volatile u16 *)0x04000102 = 0;
        *(volatile u16 *)0x04000100 = 0;
        *(volatile u16 *)0x04000102 = 0xc1;
        OSi_UseTick.OSi_NeedResetTimer = FALSE;
    }
    OSi_EnterTimerCallback(0, (u32)OSi_CountUpTick, 0);
}

u64 OS_GetTick(void) {
    volatile u64 tick;
    volatile u16 lo;
    u32 enabled = OS_DisableInterrupts();
    lo = *(volatile u16 *)0x04000100;
    tick = *(volatile u64 *)&OSi_UseTick.OSi_TickCounter & 0x0000ffffffffffffULL;
    if ((*(volatile u32 *)0x04000214 & 8) && !(lo & 0x8000)) {
        tick++;
    }
    OS_RestoreInterrupts(enabled);
    return (tick << 16) | lo;
}

void OS_GetTickLo(void) {
    u16 t0 = *(volatile u16 *)0x4000100;
}

#pragma thumb reset

