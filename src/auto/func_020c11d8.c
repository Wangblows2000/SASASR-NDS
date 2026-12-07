/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c1390();

void func_020c11d8(s32 p0) {
    func_020c1390(((u8 *)p0 + 0x8));
}

#pragma thumb reset
