/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02091aa0();
s32 func_020999c4();

s32 func_02094e90(s32 p0, s32 p1) {
    s32 t0 = func_02091aa0(p1, 1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020999c4(p1);
    s32 v2 = 1;
    if (t1 == 0) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
