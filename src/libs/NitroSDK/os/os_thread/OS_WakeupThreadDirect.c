/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OSi_RescheduleThread();
s32 OS_RestoreInterrupts();

void OS_WakeupThreadDirect(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0x64) = 1;
    OSi_RescheduleThread(1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
