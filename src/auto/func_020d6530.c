/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129700[];

s32 func_020d6530(void) {
    return *(u16 *)data_02129700;
}

#pragma thumb reset
