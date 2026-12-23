/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2S_GetBG0ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x4001008) >> 8) << 0xb) + 0x6200000);
}

#pragma thumb reset
