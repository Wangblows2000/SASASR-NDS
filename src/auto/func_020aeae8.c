/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad2cc();

void func_020aeae8(s32 p0, u8 *p1, s32 p2) {
    *(u8 *)((u8 *)p1 + 0x2) = 0x67;
    func_020ad2cc(p0, p1, p2);
}

#pragma thumb reset
