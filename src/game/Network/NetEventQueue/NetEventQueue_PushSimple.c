/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetHeap_Alloc();
s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

void NetEventQueue_PushSimple(u8 *p0, s32 p1) {
    s32 t0 = NetHeap_Alloc(*(u32 *)((u8 *)p0 + 0x8), 0xc, ((u32)((s32)p1 << 0x10) >> 0x10));
    *(u32 *)((u8 *)t0 + 0x8) = p1;
    s32 t1 = OS_DisableInterrupts();
    s32 v2 = *(u32 *)((u8 *)p0 + 0x4);
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = t0;
        *(u32 *)((u8 *)p0 + 0x4) = t0;
        *(u32 *)t0 = 0;
        *(u32 *)((u8 *)t0 + 0x4) = 0;
        v2 = 0;
    } else {
        *(u32 *)t0 = 0;
        *(u32 *)((u8 *)t0 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
        s32 t3 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)t3 = t0;
        *(u32 *)((u8 *)p0 + 0x4) = t0;
        v2 = t3;
    }
    OS_RestoreInterrupts(t1, v2);
}

#pragma thumb reset
