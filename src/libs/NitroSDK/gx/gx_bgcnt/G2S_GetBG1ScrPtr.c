/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2S_GetBG1ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x400100a) >> 8) << 0xb) + 0x6200000);
}

#pragma thumb reset
