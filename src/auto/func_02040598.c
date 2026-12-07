/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211784c[];

s32 func_02040598(void) {
    return *(u8 *)data_0211784c;
}

#pragma thumb reset
