/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212030c[];
s32 func_020cda5c();

s32 func_02084ff4(s32 p0) {
    s32 t0 = func_020cda5c(*(u16 *)((u8 *)data_0212030c + 0x4), 0x1d);
    return (t0 + (s32)p0);
}

#pragma thumb reset
