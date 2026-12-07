/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020596e4();

void func_02058a98(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 3;
    *(u32 *)((u8 *)p0 + 0x80) = 1;
    func_020596e4(p0);
}

#pragma thumb reset
