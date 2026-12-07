/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6858();

void func_020d6828(s32 p0, s32 p1, s32 p2) {
    func_020d6858(p0, 0x7fffffff, p1, p2);
}

#pragma thumb reset
