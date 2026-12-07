/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02077d90();

void func_02077e40(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p2;
    func_02077d90(p1, ((u8 *)p0 + 0x4), p2);
}

#pragma thumb reset
