/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cb3b8();

void func_020c92f4(s32 p0) {
    func_020cb3b8(((u8 *)p0 + 0x64));
}

#pragma thumb reset
