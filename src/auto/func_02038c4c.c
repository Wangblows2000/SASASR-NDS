/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce83c();
s32 func_020ceaa0();
s32 func_020ce960();
s32 func_020c61a4();
s32 func_0203932c();
s32 func_020c60a0();
s32 func_02038c74();

void func_02038c4c(s32 p0) {
    func_020ce83c();
    func_020ceaa0();
    func_020ce960();
    func_020c61a4();
    func_0203932c();
    func_020c60a0(1);
    func_02038c74(p0);
}

#pragma thumb reset
