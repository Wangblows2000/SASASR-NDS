/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf58[];
s32 func_020debc8();

s32 func_0206e024(s32 p0) {
    if ((s32)p0 == 0) {
        return -1;
    }
    s32 t0 = *(u32 *)data_0211bf58;
    *(u32 *)((u8 *)t0 + 0x1a90) = 3;
    *(u32 *)data_0211bf58 = 0;
    s32 t1 = func_020debc8(p0, 0x1a90, data_0211bf58, t0);
    s32 v2 = t1;
    if (t1 == 2) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
