#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL DWCi_IsError(void);
s32 DWCi_GetHostState(void);
s32 DWC_GetState(void);
void DWCi_InitSuspendRequest(u32 a, u32 b, u32 c);

BOOL DWCi_RequestSuspendMatchAsync(u32 a, u32 b, u32 c) {
    if (DWCi_IsError() || DWCi_GetMatchCnt() == NULL || !DWCi_GetHostState() ||
        (DWC_GetState() != 4 && DWC_GetState() != 5) || !DWCi_GetHostState() ||
        (DWCi_GetMatchCnt()->unk61C != 0xd && DWCi_GetMatchCnt()->unk61C != 1) || b == 0 ||
        DWCi_GetMatchCnt()->unkD == 0) {
        return FALSE;
    }
    if (DWCi_GetMatchCnt()->unk48 != 0) {
        return FALSE;
    }
    if (a != DWCi_GetMatchCnt()->unk2C) {
        DWCi_InitSuspendRequest(a, b, c);
    }
    return TRUE;
}

#pragma thumb reset
