/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce648();
s32 func_020ce688();

void func_020ce7ec(s32 p0) {
    func_020ce648(p0, 0x41);
    func_020ce688(p0, 0);
}

#pragma thumb reset
