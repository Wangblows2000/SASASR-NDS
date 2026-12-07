/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02048cf4();

void func_02049348(s32 p0, s32 p1, s32 p2) {
    func_02048cf4(((u8 *)p0 + 0x1a0), p1, p2);
}

#pragma thumb reset
