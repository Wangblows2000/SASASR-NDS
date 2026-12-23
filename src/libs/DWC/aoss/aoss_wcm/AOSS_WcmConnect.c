// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx sAossWcm;

BOOL AOSS_WcmReturnToIdle(void);
s32 WCM_ConnectAsync(void *a, void *b, u32 c);

BOOL AOSS_WcmConnect(const void *cfg, const void *opt, u32 arg) {
    u32 e = OS_DisableInterrupts();
    sAossWcm.fc = arg;
    if (opt != NULL) {
        MI_CpuCopy8(opt, sAossWcm.f24, 0x50);
    } else {
        MI_CpuFill8(sAossWcm.f24, 0, 0x50);
    }
    MIi_CpuCopy32(cfg, sAossWcm.f20, 0xc0);
    if (AOSS_WcmReturnToIdle() == TRUE) {
        sAossWcm.f18 = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    if (sAossWcm.f18 == 3 && WCM_ConnectAsync(sAossWcm.f20, sAossWcm.f24, sAossWcm.fc) == 3) {
        sAossWcm.f18 = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
