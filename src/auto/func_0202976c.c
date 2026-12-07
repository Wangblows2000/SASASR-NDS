/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020296b0();

void func_0202976c(s32 p0, s32 p1) {
    func_020296b0(p0, p1, 1);
    *(u8 *)((u8 *)p0 + 0x87c) = 1;
}

#pragma thumb reset
