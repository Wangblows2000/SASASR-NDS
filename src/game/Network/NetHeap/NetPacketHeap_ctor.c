/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetHeap_Alloc();
s32 NNS_FndCreateExpHeapEx();

s32 NetPacketHeap_ctor(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    s32 t0 = NetHeap_Alloc(p1, p2, 0x49);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    s32 t1 = NNS_FndCreateExpHeapEx(t0, p2, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t1;
    return (s32)p0;
}

#pragma thumb reset
