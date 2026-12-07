/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020751a8();

void func_020751bc(s32 p0) {
    func_020751a8(((u8 *)p0 + 0x10));
}

#pragma thumb reset
