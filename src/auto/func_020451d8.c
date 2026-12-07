/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117838[];

void func_020451d8(s32 p0) {
    *(u8 *)((u8 *)(*(u32 *)((u8 *)data_02117838 + 0x4) + (s32)p0) + 0x3359) = 1;
}

#pragma thumb reset
