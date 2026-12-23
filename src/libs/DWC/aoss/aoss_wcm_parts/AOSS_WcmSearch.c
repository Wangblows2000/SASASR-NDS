// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkStruct_0211eca0_AOSS_WcmSearch UnkStruct_0211eca0_AOSS_WcmSearch;

struct UnkStruct_0211eca0_AOSS_WcmSearch {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 *f10;
    u8 *f14;
    u32 f18;
};

#pragma thumb on

BOOL AOSS_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d) {
    u32 e;
    s32 i;
    e = OS_DisableInterrupts();
    (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f4 = d;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            sAossBssid[i] = *bssid++;
        }
        (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f10 = sAossBssid;
    } else {
        MI_CpuFill8(sAossBssid, 0xff, 6);
        (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f10 = WCM_Bssid_Any;
    }
    if (ssid != NULL && len > 0 && len <= 0x20) {
        for (i = 0; i < len; i++) {
            sAossSsid[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            sAossSsid[i] = 0;
        }
        (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f14 = sAossSsid;
    } else {
        MI_CpuFill8(sAossSsid, 0xff, 0x20);
        (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f14 = WCM_Essid_Any;
    }
    if ((*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f18 == 3) {
        if (WCM_SearchAsync((s32)(*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f10, (s32)(*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f14, (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f4) == 3) {
            (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f18 = 6;
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    } else if (AOSS_WcmReturnToIdle() == 1) {
        (*(UnkStruct_0211eca0_AOSS_WcmSearch *)&sAossWcm).f18 = 6;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
