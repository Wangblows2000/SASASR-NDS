/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6734();
s32 func_020c9674();

void func_020c95e4(s32 p0) {
    func_020d6734();
    func_020c9674(p0, 1);
}

#pragma thumb reset
