/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202b0[];

void func_0207f384(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)data_021202b0 + 0x1e298) = p0;
}

#pragma thumb reset
