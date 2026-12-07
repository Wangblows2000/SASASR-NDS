/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b3218();
s32 func_020b3798();

void func_020b322c(s32 p0) {
    func_020b3218();
    func_020b3798(((u8 *)p0 + 0x4c));
}

#pragma thumb reset
