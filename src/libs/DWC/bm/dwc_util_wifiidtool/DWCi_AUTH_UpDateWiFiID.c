#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_02074b48;

void DWCi_BM_GetWiFiInfo(UnkStruct_02074b48 *p);
BOOL DWCi_BM_SetWiFiInfo(UnkStruct_02074b48 *info, void *buf);

BOOL DWCi_AUTH_UpDateWiFiID(UnkStruct_02074b48 *dst, void *buf) {
    UnkStruct_02074b48 cur;
    DWCi_BM_GetWiFiInfo(&cur);
    dst->f0 = dst->f8;
    dst->f8 = cur.f8;
    if (DWCi_BM_SetWiFiInfo(dst, buf)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
