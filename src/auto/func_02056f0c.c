/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cb3b8();

s32 func_02056f0c(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        s32 t1 = func_020cb3b8(t0);
        if (t1 == 0) {
            *(u32 *)((u8 *)p0 + 0x8) = 0;
            *(u8 *)((u8 *)p0 + 0x10) = 0;
            *(u32 *)((u8 *)p0 + 0x20) = 0;
            return 0;
        }
    }
    return 1;
}

#pragma thumb reset
