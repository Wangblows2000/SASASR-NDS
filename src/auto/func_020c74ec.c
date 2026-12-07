/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02126df4[];

s32 func_020c74ec(void) {
    return *(u32 *)data_02126df4;
}

#pragma thumb reset
