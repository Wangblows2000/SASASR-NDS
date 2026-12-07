/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118480[];

void func_0204b7c8(s32 p0) {
    *(u32 *)((u8 *)data_02118480 + 0x8) = p0;
}

#pragma thumb reset
