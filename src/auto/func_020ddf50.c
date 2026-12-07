/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ddf6c();
extern u8 data_0212b748[];

s32 func_020ddf50(s32 p0, s32 p1) {
    s32 t0 = func_020ddf6c(p0, p1, 0xf00);
    if (t0 == 0) {
        *(u16 *)((u8 *)*(u32 *)((u8 *)data_0212b748 + 0x4) + 0x16) = 0;
    }
    return t0;
}

#pragma thumb reset
