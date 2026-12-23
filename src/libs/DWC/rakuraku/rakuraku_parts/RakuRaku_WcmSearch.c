// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkStruct_0211ecf0_RakuRaku_WcmSearch UnkStruct_0211ecf0_RakuRaku_WcmSearch;

struct UnkStruct_0211ecf0_RakuRaku_WcmSearch {
    u8 pad0[0x2c];
    u32 f2c;
    u8 pad30[0x14];
    u8 *f44;
    u8 *f48;
    u8 pad4c[0x14];
    u32 f60;
};

#pragma thumb on

BOOL RakuRaku_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d) {
    u32 e;
    s32 i;
    e = OS_DisableInterrupts();
    (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f60 = d;
    (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f44 = sRakuRakuBssid;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            sRakuRakuBssid[i] = *bssid++;
        }
    } else {
        MI_CpuFill8(sRakuRakuBssid, 0xff, 6);
        (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f44 = WCM_Bssid_Any;
    }
    (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f48 = sRakuRakuSsid;
    if (ssid != NULL && len > 0 && len < 0x20) {
        for (i = 0; i < len; i++) {
            sRakuRakuSsid[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            sRakuRakuSsid[i] = 0;
        }
    } else {
        MI_CpuFill8(sRakuRakuSsid, 0xff, 0x20);
        (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f48 = WCM_Essid_Any;
    }
    if ((*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f2c == 3) {
        if (WCM_SearchAsync((s32)sRakuRakuBssid, (s32)(*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f48, (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f60) == 3) {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f2c = 6;
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    } else if (RakuRaku_WcmReturnToIdle() == 1) {
        (*(UnkStruct_0211ecf0_RakuRaku_WcmSearch *)&sRakuRaku).f2c = 6;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
