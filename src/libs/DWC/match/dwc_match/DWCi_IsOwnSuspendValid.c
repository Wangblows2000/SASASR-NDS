#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL DWC_IsServerMyself(void);

BOOL DWCi_IsOwnSuspendValid(void) {
    if (DWC_IsServerMyself()) {
        if (DWCi_GetMatchCnt()->unk61C == 0xd || DWCi_GetMatchCnt()->unk61C == 0x16) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
