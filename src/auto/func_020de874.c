/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de234();

s32 func_020de874(void) {
    s32 t0 = func_020de234();
    if (t0 != 0) {
        return 0x8000;
    }
    return *(u16 *)0x2fffcfa;
}

#pragma thumb reset
