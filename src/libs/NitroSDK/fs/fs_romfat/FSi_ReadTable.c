/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuCopy8();
s32 FSi_WaitForArchiveCompletion();

s32 FSi_ReadTable(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p0 + 0x20);
    s32 v2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p0 + 0x20) + 0x1c);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p0 + 0x20) + 0x1c) != 0) {
        MI_CpuCopy8(*(u32 *)((u8 *)p0 + 0x4));
        v2 = 0;
    } else {
        s32 t3 = ((s32 (*)())*(u32 *)((u8 *)t1 + 0x20))(t0, p1, *(u32 *)((u8 *)p0 + 0x4), p2);
        s32 t4 = FSi_WaitForArchiveCompletion(*(u32 *)((u8 *)t0 + 0x8), t3);
        v2 = t4;
    }
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + (s32)p2);
    return v2;
}

#pragma thumb reset
