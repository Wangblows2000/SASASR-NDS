/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02124130[];
s32 func_020c0310();

s32 func_020c0350(s32 p0) {
    s32 t0 = func_020c0310(data_02124130, p0);
    s32 v1 = (s32)data_02124130;
    if (t0 != 0) {
        v1 = (t0 + 0xc);
    }
    return v1;
}

#pragma thumb reset
