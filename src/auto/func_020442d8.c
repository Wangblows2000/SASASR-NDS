/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208f8d4();

s32 func_020442d8(void) {
    s32 t0 = func_0208f8d4();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
