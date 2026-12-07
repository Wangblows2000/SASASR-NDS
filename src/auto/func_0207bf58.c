/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211ecf0[];

void func_0207bf58(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)data_0211ecf0 + 0xc))(p0, *(u32 *)((u8 *)data_0211ecf0 + 0xc));
}

#pragma thumb reset
