#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_IsError(void);
u8 *DWCi_GetMatchCnt(void);
s32 DWC_GetState(void);

BOOL DWCi_CanCancelMatching(void) {
    if (DWCi_IsError()) {
        return FALSE;
    }
    if (DWCi_GetMatchCnt() == NULL || DWC_GetState() != 4 || DWCi_GetMatchCnt()[0x62a] != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
