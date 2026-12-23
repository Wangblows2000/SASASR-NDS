// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx sAossWcm;

s32 WCM_Init(u32 a, u32 b);
s32 WCM_StartupAsync(W25WmBuf *a, void (*cb)(void *));
void AOSS_WcmNotify(void *arg);

BOOL AOSS_WcmStartup(void *cb, u8 *buf, u32 size) {
    u32 e = OS_DisableInterrupts();
    W25WmBuf *p = (W25WmBuf *)(((u32)buf + 0x53) & ~3);
    u32 q;
    sAossWcm.f24 = buf;
    sAossWcm.f8 = p;
    q = ((u32)p + 0x2f) & ~0x1f;
    sAossWcm.f0 = q;
    q = (q + 0x231f) & ~0x1f;
    sAossWcm.f20 = (void *)q;
    q = (q + 0xdf) & ~0x1f;
    p->f4 = q;
    sAossWcm.f8->f8 = (u32)(buf + size) - sAossWcm.f8->f4;
    sAossWcm.f8->fc = 0;
    sAossWcm.f8->f0 = 3;
    sAossWcm.f1c = cb;
    if (sAossWcm.f18 == 0) {
        if (WCM_Init(sAossWcm.f0, 0x2300) != 0) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        sAossWcm.f18 = 1;
    }
    if (sAossWcm.f18 == 1) {
        if (WCM_StartupAsync(sAossWcm.f8, AOSS_WcmNotify) != 3) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        sAossWcm.f18 = 4;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
