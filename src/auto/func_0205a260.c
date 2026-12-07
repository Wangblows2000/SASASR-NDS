/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020589a4();
s32 func_02038344();

s32 func_0205a260(s32 p0) {
    func_020589a4();
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
