/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bfa4[];

s32 func_02071bd8(void) {
    return *(u32 *)((u8 *)data_0211bfa4 + 0x4);
}

#pragma thumb reset
