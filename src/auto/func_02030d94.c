/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0094[];

void func_02030d94(s32 p0, s32 p1) {
    if (*(u8 *)((*(u32 *)((u8 *)*(u32 *)data_027e0094 + 0xc) + (*(u32 *)*(u32 *)data_027e0094 * 0x28)) + 0x24) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x168);
        *(u32 *)((u8 *)p0 + 0x168) = (*(u32 *)((u8 *)p0 + 0x168) + 0x1);
        *(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x16c) = p1;
    }
}

#pragma thumb reset
