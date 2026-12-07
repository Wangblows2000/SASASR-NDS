/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020661f4();

void func_020647e8(u8 *p0, s32 p1) {
    func_020661f4((*(u32 *)((u8 *)p0 + 0x30) + 0x2a4), p1, *(u32 *)((u8 *)p0 + 0x30));
}

#pragma thumb reset
