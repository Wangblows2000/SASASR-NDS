/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2_GetBG0ScrPtr(void) {
    return ((((s32)(0x1f00 & *(volatile u16 *)0x4000008) >> 8) << 0xb) + ((((u32)(0x38000000 & *(volatile u32 *)0x4000000) >> 0x1b) << 0x10) + 0x6000000));
}

#pragma thumb reset
