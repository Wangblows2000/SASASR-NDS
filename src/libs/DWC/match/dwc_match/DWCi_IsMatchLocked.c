#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *DWCi_GetMatchCnt(void);
BOOL DWC_IsServerMyself(void);
BOOL DWCi_IsMatchUnlocked(void);

BOOL DWCi_IsMatchLocked(void) {
    if (DWCi_GetMatchCnt()->unk7D4 == 0) {
        return FALSE;
    }
    if (DWC_IsServerMyself() &&
        (DWCi_GetMatchCnt()->unk15 == 1 || DWCi_GetMatchCnt()->unk15 == 3 || DWCi_GetMatchCnt()->unk15 == 2) &&
        !DWCi_IsMatchUnlocked()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
