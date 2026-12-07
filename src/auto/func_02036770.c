/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020211dc();
extern u8 data_027e006c[];
s32 func_02007e44();

void func_02036770(void) {
    func_020211dc();
    func_02007e44(*(u32 *)((u8 *)*(u32 *)data_027e006c + 0x4c), 0x10);
}

#pragma thumb reset
