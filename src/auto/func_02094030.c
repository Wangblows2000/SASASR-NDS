/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02099df4();
s32 func_020942f8();
s32 func_02094058();

void func_02094030(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_02099df4();
    if (t0 != 0) {
        func_020942f8(p0, p1, p2);
        return;
    }
    func_02094058(p0, p1, p2);
}

#pragma thumb reset
