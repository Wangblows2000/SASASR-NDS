/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce8f4();

void func_02039290(u8 *p0) {
    func_020ce8f4();
    *(u32 *)((u8 *)p0 + 0x4) = 0x14;
}

#pragma thumb reset
