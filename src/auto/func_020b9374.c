/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b9290();

s32 func_020b9374(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_020b9290(p0, p1, p3);
    s32 t1 = func_020b9290(((u8 *)p2 + 0xc), 8, t0);
    s32 v2 = (t1 + (s32)p1);
    if ((0x10000 & (t1 + (s32)p1)) != 0) {
        v2 = ((u32)((v2 + 0x1) << 0x10) >> 0x10);
    }
    if (v2 != 0xffff) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
