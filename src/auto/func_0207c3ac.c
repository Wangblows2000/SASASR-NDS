/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120228[];

s32 func_0207c3ac(void) {
    return *(s8 *)((u8 *)*(u32 *)data_02120228 + 0x16);
}

#pragma thumb reset
