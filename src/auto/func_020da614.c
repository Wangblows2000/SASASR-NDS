/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020daa74();
s32 func_020da4b4();

s32 func_020da614(s32 p0) {
    s32 t0 = func_020daa74();
    if (t0 != 0) {
        s32 t1 = func_020da4b4(0x10, ((u32)((s32)p0 << 0x10) >> 0x10), 0);
        return t1;
    }
    return 0;
}

#pragma thumb reset
