/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205ccc0(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xcc) = 1;
    return 0;
}

#pragma thumb reset
