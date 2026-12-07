/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210bff4[];
s32 func_02053b88();

void func_0206c9f8(s32 p0) {
    s32 t0 = func_02053b88(((u8 *)p0 + 0x2), data_0210bff4);
    *(u16 *)t0 = 0;
    *(u8 *)((u8 *)t0 + 0x2) = 0;
}

#pragma thumb reset
