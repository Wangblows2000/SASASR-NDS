/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce83c();
s32 func_020c5f24();

void func_020c61a4(void) {
    func_020ce83c();
    func_020c5f24();
    *(volatile u32 *)0x4000600 = (0x80000000 | (*(volatile u32 *)0x4000600 & 0x3fffffff));
}

#pragma thumb reset
