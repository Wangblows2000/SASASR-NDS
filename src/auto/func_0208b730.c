/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];

void func_0208b730(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x4c) = p0;
}

#pragma thumb reset
