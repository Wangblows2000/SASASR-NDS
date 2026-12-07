/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b7bec();

void func_020b8ac4(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020b7bec(p0, p1, p2, 0, 0, p3);
}

#pragma thumb reset
