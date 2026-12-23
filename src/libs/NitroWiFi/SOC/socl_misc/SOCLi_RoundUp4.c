/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_RoundUp4(s32 p0) {
    return ((s32)((u8 *)p0 + 0x3) & ~3);
}

#pragma thumb reset
