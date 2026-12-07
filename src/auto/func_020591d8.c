/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02056dbc();

s32 func_020591d8(void) {
    s32 t0 = func_02056dbc();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
