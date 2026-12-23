#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_02073dec;

void DWCi_BM_GetWiFiInfo(UnkStruct_02073dec *p);

BOOL DWC_Auth_CheckWiFiIDNeedCreate(void) {
    UnkStruct_02073dec cur;
    DWCi_BM_GetWiFiInfo(&cur);
    if (cur.f8 == 0 && cur.f0 == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
