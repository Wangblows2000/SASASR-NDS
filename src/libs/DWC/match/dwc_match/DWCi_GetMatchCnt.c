/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMatchState_dwc_match[];

s32 DWCi_GetMatchCnt(void) {
    return *(u32 *)((u8 *)sMatchState_dwc_match + 0x4);
}

#pragma thumb reset
