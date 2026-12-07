/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];

void func_02091b08(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x28) = *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x24);
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x24) = p0;
}

#pragma thumb reset
