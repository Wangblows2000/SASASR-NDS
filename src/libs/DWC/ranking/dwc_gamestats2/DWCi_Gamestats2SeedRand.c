/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRandValue_dwc_gamestats2[];

void DWCi_Gamestats2SeedRand(s32 p0) {
    *(u32 *)sRandValue_dwc_gamestats2 = (((s32)p0 << 0x10) | (s32)p0);
}

#pragma thumb reset
