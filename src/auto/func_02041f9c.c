/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02041f9c(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0xd0);
}

#pragma thumb reset
