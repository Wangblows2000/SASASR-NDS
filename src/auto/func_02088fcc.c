/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];

s32 func_02088fcc(void) {
    return *(u32 *)data_02120364;
}

#pragma thumb reset
