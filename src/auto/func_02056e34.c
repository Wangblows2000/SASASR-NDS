/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02057010();

s32 func_02056e34(s32 p0, s32 p1) {
    s32 t0 = func_02057010(p1, ((u8 *)p0 + 0x6bc), p0);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
