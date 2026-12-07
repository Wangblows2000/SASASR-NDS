/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];

s32 func_0209a81c(s32 p0) {
    return *(u8 *)((u8 *)(*(u32 *)data_02120d5c + ((s32)p0 * 0x38)) + 0x1d);
}

#pragma thumb reset
