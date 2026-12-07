/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205b878();
s32 func_02038344();

s32 func_0205ba1c(s32 p0) {
    func_0205b878();
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
