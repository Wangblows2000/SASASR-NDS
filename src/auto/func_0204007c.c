/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117614[];

void func_0204007c(s32 p0) {
    *(u8 *)((u8 *)data_02117614 + 0x2) = p0;
}

#pragma thumb reset
