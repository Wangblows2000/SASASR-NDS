/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_020394b4();

void func_02039498(s32 p0, s32 p1) {
    s32 t0 = func_02038328(0x88);
    if (t0 != 0) {
        func_020394b4(t0, p0, p1);
    }
}

#pragma thumb reset
