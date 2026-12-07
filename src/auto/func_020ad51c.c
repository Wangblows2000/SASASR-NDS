/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ae3f0();
s32 func_020af11c();
s32 func_020af148();

void func_020ad51c(s32 p0) {
    s32 t0 = func_020ae3f0();
    if (t0 != 0) {
        s32 t1 = func_020af11c(p0);
        if (t1 != 0) {
            func_020af148(p0);
        }
    }
}

#pragma thumb reset
