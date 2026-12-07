/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203b0a8();
s32 func_02038344();

s32 func_0204af00(s32 p0) {
    func_0203b0a8();
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
