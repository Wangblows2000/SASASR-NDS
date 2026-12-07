/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a48[];

s32 func_020d7d8c(void) {
    return *(u16 *)data_02129a48;
}

#pragma thumb reset
