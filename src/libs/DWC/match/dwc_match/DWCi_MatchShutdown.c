/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_SetMatchCnt();
extern u8 sMatchState_dwc_match[];
s32 DWC_Free();
s32 DWCi_ClearGameMatchKeys();

void DWCi_MatchShutdown(void) {
    DWCi_SetMatchCnt(0);
    s32 t0 = *(u32 *)((u8 *)sMatchState_dwc_match + 0xc);
    if (t0 != 0) {
        DWC_Free(4, t0, 0);
        *(u32 *)((u8 *)sMatchState_dwc_match + 0xc) = 0;
    }
    DWCi_ClearGameMatchKeys();
}

#pragma thumb reset
