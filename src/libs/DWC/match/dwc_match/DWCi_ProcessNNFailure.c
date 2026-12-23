#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void DWCi_StopMatchingWithError(s32 code, s32 err);

BOOL DWCi_ProcessNNFailure(BOOL ok) {
    if (ok) {
        return TRUE;
    }
    if (DWCi_GetMatchCnt()->unk15 != 3) {
        DWCi_GetMatchCnt()->unk5F9++;
    }
    if (DWCi_GetMatchCnt()->unk15 == 3 || DWCi_GetMatchCnt()->unk798 != 0 || DWCi_GetMatchCnt()->unk5F9 >= 5) {
        DWCi_StopMatchingWithError(6, -20 - 86400);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
