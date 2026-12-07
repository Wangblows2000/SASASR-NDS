/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114f6c[];

void func_02037fc8(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((u32)(s32)p1 < (u32)0x14) {
        v0 = 0x14;
    }
    *(u32 *)((u8 *)data_02114f6c + ((s32)p0 << 2)) = ((v0 + 0x1f) & ~0x1f);
}

#pragma thumb reset
