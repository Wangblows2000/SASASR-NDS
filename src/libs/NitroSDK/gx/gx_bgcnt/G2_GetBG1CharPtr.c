/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G2_GetBG1CharPtr(void) {
    return ((((s32)(0x3c & *(volatile u16 *)0x400000a) >> 2) << 0xe) + ((((u32)(0x7000000 & *(volatile u32 *)0x4000000) >> 0x18) << 0x10) + 0x6000000));
}

#pragma thumb reset
