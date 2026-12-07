/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020585f8(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x92) = p1;
    return 0;
}

#pragma thumb reset
