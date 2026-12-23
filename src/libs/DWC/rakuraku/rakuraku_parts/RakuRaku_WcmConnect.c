// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct W25WmCtx2_RakuRaku_WcmConnect W25WmCtx2_RakuRaku_WcmConnect;

struct W25WmCtx2_RakuRaku_WcmConnect {
    u32 f0;
    void *(*f4)(u32 size);
    W25WmBuf *f8;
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

BOOL RakuRaku_WcmConnect(const void *cfg, const void *opt, u32 arg) {
    u32 e = OS_DisableInterrupts();
    (*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f58 = arg;
    if (opt != NULL) {
        MI_CpuCopy8(opt, (*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f28, 0x60);
    } else {
        MI_CpuFill8((*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f28, 0, 0x60);
    }
    MIi_CpuCopy32(cfg, (*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f4c, 0xc0);
    if (RakuRaku_WcmReturnToIdle() == TRUE) {
        (*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f2c = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    if ((*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f2c == 3 && WCM_ConnectAsync((*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f4c, (*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f28, (void *)(*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f58) == 3) {
        (*(W25WmCtx2_RakuRaku_WcmConnect *)&sRakuRaku).f2c = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
