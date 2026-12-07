/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205e118();
s32 func_020213dc();
s32 func_020208e0();

void func_02022114(u8 *p0) {
    func_0205e118(0xc1489c3f, 0, 0);
    func_020213dc(p0);
    func_020208e0((*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
}

#pragma thumb reset
