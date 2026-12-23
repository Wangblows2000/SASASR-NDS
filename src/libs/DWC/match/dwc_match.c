#include <nitro/types.h>
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/GameSpy/natneg/natneg.h"

#pragma thumb on

void DWCi_FreeNatNegotiation(void) {
    s32 t0 = *(u32 *)((u8 *)&sMatchState_dwc_match);
    if (t0 == 0) {
        ((s32 (*)())NNFreeNegotiateList)(((u8 *)&sMatchState_dwc_match), t0);
        return;
    }
    *(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0x8) = 1;
}

s32 DWCi_CancelMatching(void) {
    s32 t0 = DWCi_CanCancelMatching();
    s32 v1;
    if (t0 != 0) {
        DWCi_DoCancelMatching();
        v1 = 1;
    } else {
        DWCi_GetMatchCnt();
        v1 = 0;
    }
    s32 t2 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t2 + 0x7b5) = 0;
    return v1;
}

BOOL DWCi_CanCancelMatching(void) {
    if (DWCi_IsError()) {
        return FALSE;
    }
    if (((u8 * (*)(void))DWCi_GetMatchCnt)() == NULL || DWC_GetState() != 4 || ((u8 * (*)(void))DWCi_GetMatchCnt)()[0x62a] != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

