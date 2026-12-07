/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8e14();
s32 func_02077fd4();

s32 func_02077b80(void) {
    s32 t0 = func_020b8e14();
    if (t0 < 0) {
        return -1;
    }
    s32 t1 = func_02077fd4(t0);
    s32 v2 = t1;
    if (t1 != 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return -v2;
}

#pragma thumb reset
