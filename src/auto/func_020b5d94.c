/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b5490();

s32 func_020b5d94(s32 p0) {
    func_020b5490();
    if ((u32)(s32)p0 >= (u32)0x1c) {
        return 3;
    }
    if ((u32)(s32)p0 >= (u32)0x16) {
        return 2;
    }
    s32 v0 = 1;
    if ((u32)(s32)p0 < (u32)0x10) {
        v0 = 0;
    }
    return v0;
}

#pragma thumb reset
