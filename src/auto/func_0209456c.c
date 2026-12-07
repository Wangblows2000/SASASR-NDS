/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

s32 func_0209456c(void) {
    s32 t0 = func_020996c0();
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
