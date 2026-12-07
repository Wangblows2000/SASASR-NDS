/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120374[];

void func_02089b48(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)data_02120374 + 0x1370) = p0;
}

#pragma thumb reset
