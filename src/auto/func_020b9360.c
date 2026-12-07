/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b9290();
s32 func_020b9350();

void func_020b9360(s32 p0, s32 p1) {
    s32 t0 = func_020b9290(p0, p1, 0);
    func_020b9350(((u32)(t0 << 0x10) >> 0x10));
}

#pragma thumb reset
