/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 NNS_FndFreeToExpHeap();
s32 OS_RestoreInterrupts();

void NetHeap_Free(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    NNS_FndFreeToExpHeap(*(u32 *)((u8 *)p0 + 0x4), p1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
