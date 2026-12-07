/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120fcc[];

s32 func_0209dd6c(void) {
    return (s32)data_02120fcc;
}

#pragma thumb reset
