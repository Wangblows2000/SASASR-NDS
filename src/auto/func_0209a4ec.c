/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];
s32 func_020d5174();
s32 func_0209a4b0();
s32 func_02099f40();

void func_0209a4ec(s32 p0) {
    *(u32 *)data_02120d5c = p0;
    func_020d5174(p0, 0, 0x728);
    *(u16 *)((u8 *)*(u32 *)data_02120d5c + 0x720) = 0x5b9;
    func_0209a4b0(0x4e20, 0x5b9);
    func_02099f40();
}

#pragma thumb reset
