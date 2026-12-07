/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dc5c[];

s32 func_02072f58(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)data_0211dc5c + 0x4) + 0x1004);
}

#pragma thumb reset
