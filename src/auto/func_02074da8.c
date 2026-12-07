/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074dc8();
s32 func_02074e10();

s32 func_02074da8(s32 p0) {
    s32 t0 = func_02074dc8();
    if (t0 != 0) {
        s32 t1 = func_02074e10(p0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
