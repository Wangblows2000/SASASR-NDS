/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_gamestats2[];

s32 DWCi_Gamestats2GetResponse(u8 *p0) {
    *(u32 *)p0 = *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x6c);
    return *(u32 *)((u8 *)sWork_dwc_gamestats2 + 0x68);
}

#pragma thumb reset
