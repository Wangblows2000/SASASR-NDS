/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];
extern u8 data_0210e280[];
s32 func_020d680c();

void func_02088c3c(s32 p0) {
    func_020d680c(p0, data_0210e280, *(u8 *)(*(u32 *)data_02120364 + 0x4cc), *(u8 *)((u8 *)(*(u32 *)data_02120364 + 0x4cc) + 0x1), *(u8 *)((u8 *)(*(u32 *)data_02120364 + 0x4cc) + 0x2), *(u8 *)((u8 *)(*(u32 *)data_02120364 + 0x4cc) + 0x3));
}

#pragma thumb reset
