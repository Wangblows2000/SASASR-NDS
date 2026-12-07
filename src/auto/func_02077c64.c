/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b89f8();

void func_02077c64(s32 p0, u8 *p1, s32 p2) {
    *(u8 *)p1 = p2;
    func_020b89f8(p0, p1, p2);
}

#pragma thumb reset
