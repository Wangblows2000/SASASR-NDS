/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202b0[];

s32 func_0207f3a0(void) {
    return (*(u32 *)data_021202b0 + 0x1e280);
}

#pragma thumb reset
