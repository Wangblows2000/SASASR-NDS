/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02021678();
s32 func_02021664();

void func_020216bc(s32 p0) {
    func_02021678(p0, 3, 0xa);
    func_02021664(p0, 3, 0xc);
}

#pragma thumb reset
