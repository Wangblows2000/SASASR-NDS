/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd40[];

void func_02075758(s32 p0, s32 p1) {
    if (*(u32 *)data_0211dd40 != 9) {
        *(u32 *)data_0211dd40 = p0;
        *(u32 *)((u8 *)data_0211dd40 + 0x4) = p1;
    }
}

#pragma thumb reset
