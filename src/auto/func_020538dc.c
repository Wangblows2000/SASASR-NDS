/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c68c();

void func_020538dc(s32 p0, s32 p1) {
    func_0206c68c(((u8 *)p1 + 0x14), *(u32 *)0x2fffc3c, *(u32 *)0x2fffc3c);
}

#pragma thumb reset
