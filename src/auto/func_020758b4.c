/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd50[];

void func_020758b4(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_0211dd50 + 0x4) = p0;
    *(u32 *)data_0211dd50 = p1;
}

#pragma thumb reset
