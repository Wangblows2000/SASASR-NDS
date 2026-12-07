/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205992c();

s32 func_0205a68c(void) {
    s32 t0 = func_0205992c();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
