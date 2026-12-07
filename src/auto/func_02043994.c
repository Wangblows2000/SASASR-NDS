/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02092588();

s32 func_02043994(void) {
    s32 t0 = func_02092588();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
