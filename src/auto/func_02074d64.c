/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074d10();

void func_02074d64(u8 *p0, s32 p1, s32 p2) {
    func_02074d10(p0, p2, 0, 0x7ff);
    *(u32 *)((u8 *)p0 + 0x4) = p1;
}

#pragma thumb reset
