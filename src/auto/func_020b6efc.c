/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b5b8c();

s32 func_020b6efc(void) {
    s32 t0 = func_020b5b8c();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
