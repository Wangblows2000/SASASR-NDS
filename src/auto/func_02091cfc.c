/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];

void func_02091cfc(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x78))(p0, p1, *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x7c));
}

#pragma thumb reset
