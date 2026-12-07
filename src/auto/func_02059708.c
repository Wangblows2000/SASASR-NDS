/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02058f9c();
s32 func_0205971c();

s32 func_02059708(s32 p0) {
    func_02058f9c();
    func_0205971c(p0);
    return 0;
}

#pragma thumb reset
