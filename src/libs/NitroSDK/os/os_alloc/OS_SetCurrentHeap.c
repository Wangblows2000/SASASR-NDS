/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 OSiHeapInfo[];
s32 OS_RestoreInterrupts();

s32 OS_SetCurrentHeap(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)*(u32 *)((u8 *)OSiHeapInfo + ((s32)p0 << 2));
    s32 t2 = *(u32 *)((u8 *)OSiHeapInfo + ((s32)p0 << 2));
    *(u32 *)t2 = p1;
    OS_RestoreInterrupts(t0, t2, ((s32)p0 << 2));
    return t1;
}

#pragma thumb reset
