/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206b480();

void func_020544d8(s32 p0, u8 *p1, s32 p2) {
    func_0206b480(p0, *(u32 *)((u8 *)p1 + 0x1c), 0);
    *(u8 *)((u8 *)p0 + 0x30) = p2;
}

#pragma thumb reset
