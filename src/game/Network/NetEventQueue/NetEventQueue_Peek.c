/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

s32 NetEventQueue_Peek(u8 *p0) {
    OS_DisableInterrupts();
    s32 t0 = *(u32 *)p0;
    OS_RestoreInterrupts();
    return t0;
}

#pragma thumb reset
