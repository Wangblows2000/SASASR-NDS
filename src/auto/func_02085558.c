/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212030c[];

void func_02085558(s32 p0) {
    *(u8 *)((u8 *)data_0212030c + 0x1) = p0;
}

#pragma thumb reset
