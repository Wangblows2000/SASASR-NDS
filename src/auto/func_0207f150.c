/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

void func_0207f150(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_0212028c + 0x18) = p0;
    *(u32 *)((u8 *)data_0212028c + 0x1c) = p1;
}

#pragma thumb reset
