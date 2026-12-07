/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd48[];

s32 func_0207587c(void) {
    return *(u32 *)data_0211dd48;
}

#pragma thumb reset
