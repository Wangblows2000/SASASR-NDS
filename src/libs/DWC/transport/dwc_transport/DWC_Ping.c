#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_IsError(u8 aid);
void *DWCi_GetGT2ConnectionByAid(u8 aid);
u8 DWC_GetMyAID(void);
s32 gt2GetConnectionState(void *p);
void gt2Ping(void *p);

BOOL DWC_Ping(u8 aid) {
    void *p;
    if (DWCi_IsError(aid)) {
        return FALSE;
    }
    p = DWCi_GetGT2ConnectionByAid(aid);
    if (aid == DWC_GetMyAID() || p == NULL || gt2GetConnectionState(p) != 1) {
        return FALSE;
    }
    gt2Ping(p);
    return TRUE;
}

#pragma thumb reset
