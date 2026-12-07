/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212027c[];

void func_0207cf2c(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)data_0212027c + 0x124) = p0;
}

#pragma thumb reset
