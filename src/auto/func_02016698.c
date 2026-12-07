/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02015598();

s32 func_02016698(u8 *p0) {
    s32 t0 = func_02015598(*(u32 *)((u8 *)p0 + 0x4));
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
