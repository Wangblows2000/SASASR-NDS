/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c74f8();
s32 func_020c8044();

s32 func_020c7fc4(s32 p0, s32 p1) {
    s32 t0 = func_020c74f8(p1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020c8044(p0, *(u8 *)((u8 *)t0 + 0x9), *(u16 *)((u8 *)t0 + 0x4), *(u8 *)((u8 *)t0 + 0x8), t0, p1);
    return t1;
}

#pragma thumb reset
