/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuCopy();

s32 SOCLi_MemCpy(s32 p0, s32 p1, u8 *p2) {
    s32 t0 = *(u32 *)((u8 *)p2 + 0x14);
    s32 t1 = *(u32 *)((u8 *)p2 + 0x1c);
    s32 v2 = t0;
    s32 v3 = t1;
    if (t0 > (s32)p1) {
        v2 = (s32)p1;
        v3 = 0;
    } else {
        s32 v4 = v3;
        if (v3 > ((s32)p1 - v2)) {
            v4 = ((s32)p1 - v2);
        }
        v3 = v4;
    }
    if (v2 > 0) {
        MI_CpuCopy(*(u32 *)((u8 *)p2 + 0x10), p0, v2);
        *(u32 *)((u8 *)p2 + 0x10) = (*(u32 *)((u8 *)p2 + 0x10) + v2);
        *(u32 *)((u8 *)p2 + 0x14) = (*(u32 *)((u8 *)p2 + 0x14) - v2);
    }
    if (v3 > 0) {
        MI_CpuCopy(*(u32 *)((u8 *)p2 + 0x18), ((s32)p0 + v2), v3);
        *(u32 *)((u8 *)p2 + 0x18) = (*(u32 *)((u8 *)p2 + 0x18) + v3);
        *(u32 *)((u8 *)p2 + 0x1c) = (*(u32 *)((u8 *)p2 + 0x1c) - v3);
    }
    return (v2 + v3);
}

#pragma thumb reset
