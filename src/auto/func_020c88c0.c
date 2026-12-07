/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c6d04();

s32 func_020c88c0(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x128);
    if (t0 == 0) {
        s32 t1 = func_020c6d04(p0, p1, p2, t0);
        if (t1 == 0) {
            return 0;
        }
    }
    *(u32 *)((u8 *)p0 + 0x128) = (*(u32 *)((u8 *)p0 + 0x128) + 0x1);
    return 1;
}

#pragma thumb reset
