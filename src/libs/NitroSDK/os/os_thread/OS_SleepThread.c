/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OSi_InsertLinkToQueue();
s32 OSi_RescheduleThread();
s32 OS_RestoreInterrupts();

void OS_SleepThread(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x8);
    if ((s32)p0 != 0) {
        *(u32 *)((u8 *)t1 + 0x78) = p0;
        OSi_InsertLinkToQueue(p0, t1);
    }
    *(u32 *)((u8 *)t1 + 0x64) = 0;
    OSi_RescheduleThread(0);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
