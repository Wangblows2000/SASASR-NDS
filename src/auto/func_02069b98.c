/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210b2d0[];

s32 func_02069b98(s32 p0) {
    return *(u32 *)((u8 *)data_0210b2d0 + ((s32)p0 << 2));
}

#pragma thumb reset
