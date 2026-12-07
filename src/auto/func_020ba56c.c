/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b93e0();
s32 func_020b96c8();

s32 func_020ba56c(void) {
    s32 t0 = func_020b93e0();
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = func_020b96c8(t0);
    return t1;
}

#pragma thumb reset
