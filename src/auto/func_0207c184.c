/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211ee5c[];
s32 func_020e1294();

s32 func_0207c184(s32 p0) {
    func_020e1294(p0, data_0211ee5c, 0xe8);
    return 1;
}

#pragma thumb reset
