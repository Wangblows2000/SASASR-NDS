/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117860[];

s32 func_02048c4c(void) {
    return *(u32 *)data_02117860;
}

#pragma thumb reset
