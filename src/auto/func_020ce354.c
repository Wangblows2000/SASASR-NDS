/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a7c[];

s32 func_020ce354(void) {
    return *(u16 *)data_02113a7c;
}

#pragma thumb reset
