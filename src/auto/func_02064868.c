/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02065d00();

s32 func_02064868(s32 p0) {
    func_02065d00(((u8 *)p0 + 0xc));
    return (s32)p0;
}

#pragma thumb reset
