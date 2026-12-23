/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OS_DisableScheduler();
s32 OSi_UnlockAllMutex();
s32 OSi_RemoveSpecifiedLinkFromQueue();
s32 OSi_RemoveThreadFromList();
s32 OS_WakeupThread();
s32 OS_EnableScheduler();
s32 OS_RescheduleThread();
s32 OS_Terminate();

void OSi_ExitThread_Destroy(void) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x8);
    OS_DisableScheduler(*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x8));
    OSi_UnlockAllMutex(t0);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x78);
    if (t1 != 0) {
        OSi_RemoveSpecifiedLinkFromQueue(t1, t0);
    }
    OSi_RemoveThreadFromList(t0);
    *(u32 *)((u8 *)t0 + 0x64) = 2;
    OS_WakeupThread((t0 + 0x9c));
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_Terminate();
}

#pragma thumb reset
