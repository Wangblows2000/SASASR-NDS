/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121b84[];

s32 func_020b5b84(void) {
    return (s32)data_02121b84;
}

#pragma thumb reset
