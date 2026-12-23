// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 sRakuRaku;

BOOL RakuRaku_WcmReturnToIdle(void);
s32 WCM_ConnectAsync(void *a, void *b, u32 c);

BOOL RakuRaku_WcmConnect(const void *cfg, const void *opt, u32 arg) {
    u32 e = OS_DisableInterrupts();
    sRakuRaku.f58 = arg;
    if (opt != NULL) {
        MI_CpuCopy8(opt, sRakuRaku.f28, 0x60);
    } else {
        MI_CpuFill8(sRakuRaku.f28, 0, 0x60);
    }
    MIi_CpuCopy32(cfg, sRakuRaku.f4c, 0xc0);
    if (RakuRaku_WcmReturnToIdle() == TRUE) {
        sRakuRaku.f2c = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    if (sRakuRaku.f2c == 3 && WCM_ConnectAsync(sRakuRaku.f4c, sRakuRaku.f28, sRakuRaku.f58) == 3) {
        sRakuRaku.f2c = 8;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
