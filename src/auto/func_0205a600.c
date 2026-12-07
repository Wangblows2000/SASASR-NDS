/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02056e88();
s32 func_020598e8();
s32 func_02038344();

s32 func_0205a600(s32 p0) {
    func_02056e88(((u8 *)p0 + 0x94));
    func_020598e8(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
