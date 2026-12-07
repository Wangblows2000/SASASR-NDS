/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211e034[];
s32 func_0207798c();

s32 func_02077964(s32 p0, s32 p1) {
    s32 t0 = func_0207798c(-1, p0, p1, 0, data_0211e034);
    return ((u32)((t0 ^ -1) << 0x18) >> 0x18);
}

#pragma thumb reset
