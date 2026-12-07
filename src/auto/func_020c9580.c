/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128940[];

s32 func_020c9580(void) {
    return *(u32 *)*(u32 *)data_02128940;
}

#pragma thumb reset
