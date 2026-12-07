/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074d9c();
s32 func_02074d8c();

s32 func_02074dc8(s32 p0) {
    s32 t0 = func_02074d9c();
    if (t0 == 3) {
        s32 t1 = func_02074d8c(p0);
        if ((t1 & 4) == 4) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb reset
