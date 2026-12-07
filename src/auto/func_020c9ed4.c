/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02128940[];

s32 func_020c9ed4(void) {
    return *(u32 *)((u8 *)*(u32 *)data_02128940 + 0x1c);
}

#pragma thumb reset
