/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetHeap_Alloc();

void NetEventQueue_New(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NetHeap_Alloc(*(u32 *)((u8 *)p0 + 0x8), ((u8 *)p2 + 0xc), ((u32)((s32)p1 << 0x10) >> 0x10));
    *(u32 *)((u8 *)t0 + 0x8) = p1;
}

#pragma thumb reset
