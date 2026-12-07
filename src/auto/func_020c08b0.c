/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c0838();
s32 func_020c0848();

void func_020c08b0(s32 p0, s32 p1) {
    if ((1 & (s32)p1) != 0) {
        func_020c0838(p0);
    }
    if ((2 & (s32)p1) != 0) {
        func_020c0848(p0);
    }
}

#pragma thumb reset
