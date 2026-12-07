/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c2c8();

void func_02054498(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)p0 + 0x28) = p3;
    func_0206c2c8(p0, p1, p2);
}

#pragma thumb reset
