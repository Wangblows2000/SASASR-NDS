/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203e894();
s32 func_0203fa88();

void func_0203d460(u8 *p0) {
    func_0203e894(*(u32 *)((u8 *)p0 + 0xc));
    func_0203fa88(*(u32 *)((u8 *)p0 + 0x8));
}

#pragma thumb reset
