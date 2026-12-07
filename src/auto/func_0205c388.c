/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205c388(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xc8) = p1;
    return 0;
}

#pragma thumb reset
