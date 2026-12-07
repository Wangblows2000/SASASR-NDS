/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6748();

s32 func_020c9480(u8 *p0) {
    s32 t0 = func_020d6748(*(u16 *)p0);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
