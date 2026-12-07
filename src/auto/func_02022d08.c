/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02021678();
s32 func_02021674();

void func_02022d08(s32 p0) {
    func_02021678(p0, 0xd, 8);
    func_02021674(p0, 0xd, 9);
}

#pragma thumb reset
