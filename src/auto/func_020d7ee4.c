/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a58[];

s32 func_020d7ee4(void) {
    return *(u16 *)data_02129a58;
}

#pragma thumb reset
