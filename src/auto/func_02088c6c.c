/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];

s32 func_02088c6c(s32 p0) {
    return *(u8 *)((*(u32 *)data_02120364 + ((s32)p0 << 8)) + 0xe7);
}

#pragma thumb reset
