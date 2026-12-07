/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d755c();
s32 func_020d7568();

void func_020c98e4(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)(s32)p2) {
        func_020d755c();
        return;
    }
    func_020d7568();
}

#pragma thumb reset
