/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 NNS_FndAllocFromExpHeapEx();
s32 OS_RestoreInterrupts();

s32 NetPacketHeap_Alloc(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0xc) = (*(u32 *)((u8 *)p0 + 0xc) + 0x1);
    s32 t1 = NNS_FndAllocFromExpHeapEx(*(u32 *)((u8 *)p0 + 0x8), p1, 0x20);
    OS_RestoreInterrupts(t0);
    return t1;
}

#pragma thumb reset
