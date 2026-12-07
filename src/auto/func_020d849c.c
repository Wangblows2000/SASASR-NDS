/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d84a8();

s32 func_020d849c(void) {
    s32 t0 = func_020d84a8();
    return *(u16 *)t0;
}

#pragma thumb reset
