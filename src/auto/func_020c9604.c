/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c9ee8();
s32 func_020c9ee0();
s32 func_020c9674();

void func_020c9604(s32 p0) {
    s32 t0 = func_020c9ee8();
    if (t0 == 0) {
        func_020c9ee0();
    }
    func_020c9674(p0, 2);
}

#pragma thumb reset
