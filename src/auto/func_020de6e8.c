/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de228();
s32 func_020de234();
s32 func_020d74f4();
s32 func_020d5104();

s32 func_020de6e8(s32 p0) {
    s32 t0 = func_020de228();
    s32 t1 = func_020de234();
    s32 v2 = t1;
    if (t1 == 0) {
        if ((s32)p0 == 0) {
            return 6;
        }
        func_020d74f4(*(u32 *)((u8 *)t0 + 0x4), 0x7d0);
        func_020d5104(*(u32 *)((u8 *)t0 + 0x4), p0, 0x7d0);
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
