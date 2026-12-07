/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c3e4();

void func_0206c42c(u8 *p0, s32 p1) {
    func_0206c3e4(p1, *(u32 *)((u8 *)p0 + 0x8), p0);
}

#pragma thumb reset
