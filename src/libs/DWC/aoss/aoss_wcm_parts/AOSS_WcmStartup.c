// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

#ifndef W25_WMCTX2_H
#define W25_WMCTX2_H

#endif

#pragma thumb on

BOOL AOSS_WcmStartup(void *cb, u8 *buf, u32 size) {
    u32 e = OS_DisableInterrupts();
    WCMConfig *p = (WCMConfig *)(((u32)buf + 0x53) & ~3);
    u32 q;
    sAossWcm.wepDesc = (WCMWepDesc *)buf;
    sAossWcm.config = p;
    q = ((u32)p + 0x2f) & ~0x1f;
    (*(u32 *)&sAossWcm.wcmWork) = q;
    q = (q + 0x231f) & ~0x1f;
    sAossWcm.bssDesc = (void *)q;
    q = (q + 0xdf) & ~0x1f;
    (*(u32 *)&p->apListBuf) = q;
    sAossWcm.config->apListBufSize = (u32)(buf + size) - (u32)sAossWcm.config->apListBuf;
    sAossWcm.config->apListMode = 0;
    sAossWcm.config->dmaNo = 3;
    sAossWcm.callback = cb;
    if (sAossWcm.state == 0) {
        if (((s32 (*)(u32, u32))WCM_Init)((u32)sAossWcm.wcmWork, 0x2300) != 0) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        sAossWcm.state = 1;
    }
    if (sAossWcm.state == 1) {
        if (WCM_StartupAsync(sAossWcm.config, ((void (*)(void *))AOSS_WcmNotify)) != 3) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        sAossWcm.state = 4;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
