/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ae64c();
s32 func_020ae8b0();

void func_020aebb4(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p3 != 0) {
        func_020ae64c();
        return;
    }
    func_020ae8b0();
}

#pragma thumb reset
