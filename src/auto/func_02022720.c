/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02021674();
s32 func_02021664();

void func_02022720(s32 p0) {
    func_02021674(p0, -32, 7);
    func_02021664(p0, -32, 9);
}

#pragma thumb reset
