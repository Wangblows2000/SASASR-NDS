// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"

#pragma thumb on

s32 RakuRaku_WcmCopyApList(u8 *buf, s32 max) {
    s32 n;
    s32 i;
    WCM_LockApList(1);
    n = WCM_CountApList();
    if (n > 0) {
        for (i = 0; i < n; i++) {
            if (i >= max) {
                break;
            }
            MIi_CpuCopy32(((void * (*)(u16))WCM_PointApList)(i), buf, 0xc0);
            buf += 0xc0;
        }
    }
    WCM_LockApList(0);
    return n;
}

#pragma thumb reset
