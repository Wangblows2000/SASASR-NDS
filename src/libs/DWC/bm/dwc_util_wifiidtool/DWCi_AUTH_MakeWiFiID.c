#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_AUTH_GetNewWiFiInfo(void *info);
BOOL DWCi_BM_SetWiFiInfo(void *info, u8 *buf);

BOOL DWCi_AUTH_MakeWiFiID(u8 *buf) {
    u8 info[0x14];
    if (!DWCi_AUTH_GetNewWiFiInfo(info)) {
        return FALSE;
    }
    if (DWCi_BM_SetWiFiInfo(info, buf)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
