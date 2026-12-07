/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021260d4[];

s32 func_020c2e28(s32 p0) {
    return (*(u32 *)((u8 *)data_021260d4 + 0x8) + ((s32)p0 * 0x30));
}

#pragma thumb reset
