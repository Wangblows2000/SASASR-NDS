/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b217c();

void func_020b27b0(s32 p0, s32 p1) {
    s32 t0 = func_020b217c(((u8 *)p0 + 0x8));
    if (t0 == 0) {
        func_020b217c(((u8 *)p0 + 0x14), p1);
    }
}

#pragma thumb reset
