/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMatchState_dwc_match[];
s32 NNFreeNegotiateList();

void DWCi_FreeNatNegotiation(void) {
    s32 t0 = *(u32 *)sMatchState_dwc_match;
    if (t0 == 0) {
        NNFreeNegotiateList(sMatchState_dwc_match, t0);
        return;
    }
    *(u32 *)((u8 *)sMatchState_dwc_match + 0x8) = 1;
}

#pragma thumb reset
