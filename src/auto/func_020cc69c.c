/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021294e0[];

s32 func_020cc69c(void) {
    return *(u32 *)data_021294e0;
}

#pragma thumb reset
