/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d849c();

s32 func_020c96c4(void) {
    s32 t0 = func_020d849c();
    if (t0 == 1) {
        return 7;
    }
    return 3;
}

#pragma thumb reset
