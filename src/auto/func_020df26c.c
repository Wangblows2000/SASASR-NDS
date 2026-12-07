/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de228();
s32 func_020de274();
s32 func_020d74f4();
s32 func_020de114();
s32 func_020de16c();

s32 func_020df26c(s32 p0) {
    s32 t0 = func_020de228();
    s32 t1 = func_020de274(2, 9, 0xa);
    s32 v2 = t1;
    if (t1 == 0) {
        func_020d74f4((*(u32 *)((u8 *)t0 + 0x4) + 0xc), 4);
        if (*(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0xc) == 0) {
            return 3;
        }
        func_020de114(0x10, p0);
        s32 t3 = func_020de16c(0x10, 0);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 2;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset
