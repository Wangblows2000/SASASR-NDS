/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bc76c();

void func_02072318(s32 p0) {
    func_020bc76c(*(u32 *)((u8 *)p0 + 0x1124), 0x1124);
}

#pragma thumb reset
