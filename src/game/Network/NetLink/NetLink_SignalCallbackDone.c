/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_WakeupThread();
s32 OS_RestoreInterrupts();

void NetLink_SignalCallbackDone(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    *(u8 *)((u8 *)p0 + 0x3188) = 1;
    OS_WakeupThread(((u8 *)p0 + 0x3180), 1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
