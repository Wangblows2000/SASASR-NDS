/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205708c();

s32 func_02056dbc(s32 p0, s32 p1) {
    func_0205708c(((u8 *)p0 + 0x6bc), p1, 0x80);
    return 0;
}

#pragma thumb reset
