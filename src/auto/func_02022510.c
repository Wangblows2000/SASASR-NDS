/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02021678();
s32 func_0202167c();
s32 func_02021674();

void func_02022510(s32 p0) {
    func_02021678(p0, -32, 7);
    func_0202167c(p0, -32, 8);
    func_02021674(p0, -32, 9);
}

#pragma thumb reset
