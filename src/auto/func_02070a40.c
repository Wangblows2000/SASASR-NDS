/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02070b10();

void func_02070a40(s32 p0) {
    func_02070b10(((u8 *)p0 + 0xc));
}

#pragma thumb reset
