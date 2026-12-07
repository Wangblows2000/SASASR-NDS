/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd74[];

s32 func_02076714(void) {
    return *(u32 *)((u8 *)data_0211dd74 + 0x10);
}

#pragma thumb reset
