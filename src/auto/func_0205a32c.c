/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205a32c(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x88) = 0;
    return 0;
}

#pragma thumb reset
