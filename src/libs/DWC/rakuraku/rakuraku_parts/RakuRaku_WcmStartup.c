// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct W25WmCtx2_RakuRaku_WcmStartup W25WmCtx2_RakuRaku_WcmStartup;

struct W25WmCtx2_RakuRaku_WcmStartup {
    u32 f0;
    void *(*f4)(u32 size);
    WCMConfig *f8;
    void (*fc)(void *p);
    u8 pad10[0x10];
    u32 f20;
    u32 f24;
    void *f28;
    u32 f2c;
    u8 pad30[0xc];
    u32 f3c;
    u32 f40;
    u8 pad44[8];
    void *f4c;
    u8 pad50[4];
    void *f54;
    u32 f58;
    u32 f5c;
    u8 pad60[8];
    u32 f68;
    u32 f6c;
    u32 f70;
};

#ifndef W25_WMCTX2_H
#define W25_WMCTX2_H

#endif

#pragma thumb on

BOOL RakuRaku_WcmStartup(void *cb, u8 *buf, u32 size) {
    u32 e = OS_DisableInterrupts();
    WCMConfig *p = (WCMConfig *)(((u32)buf + 0x63) & ~3);
    u32 q;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f28 = buf;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f8 = p;
    q = ((u32)p + 0x2f) & ~0x1f;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f3c = q;
    q = (q + 0x231f) & ~0x1f;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f4c = (void *)q;
    q = (q + 0xdf) & ~0x1f;
    (*(u32 *)&p->apListBuf) = q;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f8->apListBufSize = (u32)(buf + size) - (u32)(*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f8->apListBuf;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f8->apListMode = 0;
    (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f8->dmaNo = 3;
    sRakuRakuWcmCallback = cb;
    if ((*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f2c == 0) {
        if (((s32 (*)(u32, u32))WCM_Init)((*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f3c, 0x2300) != 0) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f2c = 1;
    }
    if ((*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f2c == 1) {
        if (WCM_StartupAsync((*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f8, ((void (*)(void *))RakuRaku_WcmNotify)) != 3) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        (*(W25WmCtx2_RakuRaku_WcmStartup *)&sRakuRaku).f2c = 4;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
