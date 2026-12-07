/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b3ed0();
s32 func_020b23b0();

void func_020b3218(s32 p0) {
    func_020b3ed0(((u8 *)p0 + 0x4c));
    func_020b23b0(p0);
}

#pragma thumb reset
