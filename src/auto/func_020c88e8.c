/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c6d40();

void func_020c88e8(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x128);
    if (t0 != 0) {
        *(u32 *)((u8 *)p0 + 0x128) = (t0 - 0x1);
        if ((t0 - 0x1) == 0) {
            func_020c6d40(p0, 0x128, (t0 - 0x1));
        }
    }
}

#pragma thumb reset
