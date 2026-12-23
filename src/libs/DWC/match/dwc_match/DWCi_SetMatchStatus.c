/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMatchState_dwc_match[];
s32 DWCi_OnMatchStatusChange();

void DWCi_SetMatchStatus(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)sMatchState_dwc_match + 0x4) + 0x61c);
    if (t0 != (s32)p0) {
        DWCi_OnMatchStatusChange(t0, p0);
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)sMatchState_dwc_match + 0x4) + 0x61c) = p0;
}

#pragma thumb reset
