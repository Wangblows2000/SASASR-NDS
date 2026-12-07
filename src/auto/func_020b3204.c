/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b2764();
s32 func_020b4e34();

void func_020b3204(s32 p0) {
    func_020b2764();
    func_020b4e34(((u8 *)p0 + 0x4c));
}

#pragma thumb reset
