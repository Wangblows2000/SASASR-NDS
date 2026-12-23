#include <nitro/types.h>
#include "libs/NitroSDK/os/os_event.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on

void OS_InitEvent(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS
#define W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

u32 OS_WaitEventEx(CARDLockWait *ev, u32 pattern, s32 mode, u32 clearBits) {
    u32 result = 0;
    u32 enabled = OS_DisableInterrupts();
    switch (mode) {
    case 0:
        while ((ev->event.flag & pattern) != pattern) {
            OS_SleepThread((s32)&ev->event.queue);
        }
        result = *(volatile u32 *)&ev->event.flag;
        break;
    case 1:
        while (!(ev->event.flag & pattern)) {
            OS_SleepThread((s32)&ev->event.queue);
        }
        result = *(volatile u32 *)&ev->event.flag;
        break;
    }
    if (result) {
        ev->event.flag &= ~clearBits;
    }
    OS_RestoreInterrupts(enabled);
    return result;
}

void OS_SignalEvent(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    if ((s32)p1 != 0) {
        *(u32 *)p0 = (*(u32 *)p0 | (s32)p1);
        OS_WakeupThread((OSThreadQueue *)((u8 *)p0 + 0x4));
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

