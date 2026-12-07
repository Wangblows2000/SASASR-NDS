/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020567ac();
s32 func_0205a5c0();

void func_0205e560(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020567ac(0x8220, 1, 0);
    if (t0 != 0) {
        func_0205a5c0(t0, p1, p2, ((s32)((s32)p0 << 0x18) >> 0x18));
    }
}

#pragma thumb reset
