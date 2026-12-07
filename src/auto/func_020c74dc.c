/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126df4[];

s32 func_020c74dc(s32 p0) {
    s32 t0 = *(u32 *)data_02126df4;
    *(u32 *)data_02126df4 = p0;
    return t0;
}

#pragma thumb reset
