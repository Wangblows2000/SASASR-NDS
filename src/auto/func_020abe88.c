/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020abc04();

void func_020abe88(u8 *p0, s32 p1) {
    func_020abc04(*(u32 *)p0, p1, 0x100);
}

#pragma thumb reset
