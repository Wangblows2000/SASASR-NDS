/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_WakeupThread();
s32 OS_RestoreInterrupts();

void OS_SignalEvent(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    if ((s32)p1 != 0) {
        *(u32 *)p0 = (*(u32 *)p0 | (s32)p1);
        OS_WakeupThread(((u8 *)p0 + 0x4));
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
