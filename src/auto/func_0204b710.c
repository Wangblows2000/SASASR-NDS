/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c();
s32 func_02060de8();
s32 func_0204b6a0();

void func_0204b710(s32 p0, s32 p1) {
    s32 t0 = func_020e378c();
    s32 t1 = func_02060de8(p0, t0, 0x4c11db7);
    func_0204b6a0(t1, p1);
}

#pragma thumb reset
