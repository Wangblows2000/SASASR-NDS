/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];

s32 func_0209a7f8(s32 p0) {
    return (*(u32 *)data_02120d5c + ((s32)p0 * 0x38));
}

#pragma thumb reset
