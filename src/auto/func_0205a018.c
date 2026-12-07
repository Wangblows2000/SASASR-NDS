/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c65a8();
s32 func_020d9810();
s32 func_02058608();

s32 func_0205a018(s32 p0, s32 p1) {
    func_020c65a8();
    s32 t0 = func_020d9810();
    *(u32 *)((u8 *)p0 + 0x168) = t0;
    s32 t1 = func_02058608(p0, p1);
    s32 v2 = t1;
    if (t1 == 0) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
