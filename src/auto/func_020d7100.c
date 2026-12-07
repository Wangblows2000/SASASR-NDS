/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d70c4();

s32 func_020d7100(void) {
    s32 t0 = func_020d70c4();
    if ((t0 & 0x10000000) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
