/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];
s32 func_020d5208();

void func_020889b4(s32 p0) {
    func_020d5208(p0, (*(u32 *)data_02120364 + 0x440), 0x20);
    *(u8 *)((u8 *)*(u32 *)data_02120364 + 0x4e7) = 0;
}

#pragma thumb reset
