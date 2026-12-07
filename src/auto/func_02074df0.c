/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074d8c();

s32 func_02074df0(void) {
    s32 t0 = func_02074d8c();
    if ((0x10 & t0) == 0x10) {
        if ((t0 & 8) != 8) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
