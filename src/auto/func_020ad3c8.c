/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ae870();

s32 func_020ad3c8(s32 p0, s32 p1) {
    s32 t0 = ((s32)p1 - *(u32 *)((u8 *)p0 + 0x88));
    if ((u32)t0 > (u32)0x7530) {
        s32 t1 = func_020ae870(p0, 0x7530, t0);
        if (t1 == 0) {
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
