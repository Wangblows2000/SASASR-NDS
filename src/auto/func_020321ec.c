/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200ef1c();

s32 func_020321ec(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x50) = 0;
    func_0200ef1c(p0, p1);
    return 1;
}

#pragma thumb reset
