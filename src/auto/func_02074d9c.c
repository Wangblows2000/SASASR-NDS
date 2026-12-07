/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074d8c();

s32 func_02074d9c(void) {
    s32 t0 = func_02074d8c();
    return (t0 & 3);
}

#pragma thumb reset
