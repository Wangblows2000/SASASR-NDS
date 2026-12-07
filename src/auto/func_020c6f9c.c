/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c6680();
extern u8 data_02126c8c[];
s32 func_020c02b4();

void func_020c6f9c(u8 *p0) {
    func_020c6680(*(u32 *)((u8 *)p0 + 0x48));
    func_020c02b4(data_02126c8c, p0);
    *(u32 *)((u8 *)p0 + 0x2c) = (*(u32 *)((u8 *)p0 + 0x2c) & ~1);
}

#pragma thumb reset
