/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 NetHeap_Free();
s32 OS_RestoreInterrupts();

void NetEventQueue_Remove(u8 *p0, u8 *p1) {
    s32 t0 = OS_DisableInterrupts();
    u32 t1 = *(u32 *)((u8 *)p1 + 0x4);
    u32 t2 = *(u32 *)p1;
    if (t1 != 0) {
        *(u32 *)t1 = t2;
    } else {
        *(u32 *)p0 = t2;
    }
    u32 t3 = *(u32 *)p1;
    u32 t4 = *(u32 *)((u8 *)p1 + 0x4);
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0x4) = t4;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = t4;
    }
    *(u32 *)p1 = 0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    u32 t5 = *(u32 *)((u8 *)p0 + 0x8);
    NetHeap_Free(t5, p1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
