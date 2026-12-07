/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120350[];
s32 func_020d5058();
s32 func_0208e3c8();

void func_020881a0(s32 p0) {
    func_020d5058(*(u32 *)((u8 *)data_02120350 + 0x4), *(u32 *)((u8 *)data_02120350 + 0x8), 0x20);
    func_0208e3c8(1, p0);
}

#pragma thumb reset
