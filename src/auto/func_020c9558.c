/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021288dc[];

s32 func_020c9558(void) {
    return *(u32 *)data_021288dc;
}

#pragma thumb reset
