/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf5c[];
s32 func_0206f0dc();

void func_0206f324(void) {
    func_0206f0dc(8, *(u32 *)((u8 *)data_0211bf5c + 0x8), 0xc);
    func_0206f0dc(0x10, *(u32 *)((u8 *)data_0211bf5c + 0x10), 0xd28);
}

#pragma thumb reset
