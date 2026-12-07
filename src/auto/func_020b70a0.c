/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b6fec();
s32 func_020b7044();

void func_020b70a0(s32 p0, s32 p1) {
    s32 t0 = func_020b6fec();
    func_020b7044(t0, p1);
}

#pragma thumb reset
