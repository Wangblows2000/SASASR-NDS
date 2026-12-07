/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c145c();

s32 func_020c156c(u8 *p0) {
    s32 t0 = func_020c145c();
    if (t0 != 0) {
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    return t0;
}

#pragma thumb reset
