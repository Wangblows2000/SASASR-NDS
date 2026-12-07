/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e3818();

void func_020abc04(s32 p0, s32 p1, s32 p2) {
    func_020e3818();
    *(u8 *)(((s32)p0 + (s32)p2) - 0x1) = 0;
}

#pragma thumb reset
