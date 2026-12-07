/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b366c();
s32 func_020b3714();

void func_020b31e4(s32 p0) {
    s32 t0 = func_020b366c(((u8 *)p0 + 0x4c));
    if (t0 != -1) {
        func_020b3714(((u8 *)p0 + 0x4c), t0);
    }
}

#pragma thumb reset
