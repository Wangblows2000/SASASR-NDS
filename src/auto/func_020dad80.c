/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020dad2c();
s32 func_020dac5c();

s32 func_020dad80(s32 p0, s32 p1) {
    s32 t0 = func_020dad2c();
    func_020dac5c(((s32)p0 + t0), p1);
    return (s32)p0;
}

#pragma thumb reset
