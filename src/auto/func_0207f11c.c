/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

void func_0207f11c(s32 p0) {
    *(u32 *)((u8 *)data_0212028c + 0xc) = p0;
}

#pragma thumb reset
