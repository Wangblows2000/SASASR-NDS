/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OSi_ExitThread_Destroy();
s32 OS_DisableScheduler();
s32 OSi_UnlockAllMutex();
s32 OSi_CancelThreadAlarmForSleep();
s32 OSi_RemoveSpecifiedLinkFromQueue();
s32 OSi_RemoveThreadFromList();
s32 OS_WakeupThread();
s32 OS_EnableScheduler();
s32 OS_RestoreInterrupts();
s32 OS_RescheduleThread();

void OS_DestroyThread(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x20);
    if (t1 == (s32)p0) {
        OSi_ExitThread_Destroy(t1);
    }
    OS_DisableScheduler();
    OSi_UnlockAllMutex(p0);
    OSi_CancelThreadAlarmForSleep(p0);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x78);
    if (t2 != 0) {
        OSi_RemoveSpecifiedLinkFromQueue(t2, p0);
    }
    OSi_RemoveThreadFromList(p0);
    *(u32 *)((u8 *)p0 + 0x64) = 2;
    OS_WakeupThread(((u8 *)p0 + 0x9c));
    OS_EnableScheduler();
    OS_RestoreInterrupts(t0);
    OS_RescheduleThread();
}

#pragma thumb reset
