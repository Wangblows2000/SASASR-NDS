/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02074f88();

void func_02074f74(u8 *p0, s32 p1, s32 p2) {
    func_02074f88(p1, p2, *(u32 *)((u8 *)p0 + 0x24), 1);
}

#pragma thumb reset
