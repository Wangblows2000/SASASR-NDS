/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6a4[];

s32 func_020da208(s32 p0) {
    return ((s32)p0 & *(u16 *)((u8 *)data_0212b6a4 + 0x38));
}

#pragma thumb reset
