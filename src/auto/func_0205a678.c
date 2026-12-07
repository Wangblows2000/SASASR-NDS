/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02059918();

s32 func_0205a678(void) {
    s32 t0 = func_02059918();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
