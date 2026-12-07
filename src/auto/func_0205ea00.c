/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e378c();
s32 func_02060de8();

void func_0205ea00(s32 p0) {
    s32 t0 = func_020e378c();
    func_02060de8(p0, t0, 0x4c11db7);
}

#pragma thumb reset
