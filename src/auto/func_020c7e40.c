/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d9b08();
s32 func_020d9ae8();
s32 func_020d9218();

void func_020c7e40(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_020d9b08(p2, p3);
    if ((s32)p0 == t0) {
        func_020d9ae8(p2, p3, 0);
    }
    func_020d9218(p0, ((s32)p0 + (s32)p1));
}

#pragma thumb reset
