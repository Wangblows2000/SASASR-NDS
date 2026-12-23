// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

#ifndef W25_WMCTX2_H
#define W25_WMCTX2_H

#endif

#pragma thumb on

BOOL AOSS_WcmConnect(const void *cfg, const void *opt, u32 arg) {
    u32 e = OS_DisableInterrupts();
    sAossWcm.connectOption = arg;
    if (opt != NULL) {
        MI_CpuCopy8(opt, sAossWcm.wepDesc, 0x50);
    } else {
        MI_CpuFill8(sAossWcm.wepDesc, 0, 0x50);
    }
    MIi_CpuCopy32(cfg, sAossWcm.bssDesc, 0xc0);
    if (AOSS_WcmReturnToIdle() == TRUE) {
        sAossWcm.state = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    if (sAossWcm.state == 3 && WCM_ConnectAsync((u16 *)sAossWcm.bssDesc, sAossWcm.wepDesc, (void *)sAossWcm.connectOption) == 3) {
        sAossWcm.state = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
