/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c82e4();
s32 func_020c831c();

s32 func_020c8334(s32 p0) {
    s32 t0 = func_020c82e4();
    if (t0 == 0) {
        return 0;
    }
    func_020c831c(p0);
    return 1;
}

#pragma thumb reset
