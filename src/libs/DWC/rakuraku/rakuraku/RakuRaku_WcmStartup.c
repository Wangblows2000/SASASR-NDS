// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/wmctx.h>

#pragma thumb on

extern W25WmCtx2 sRakuRaku;
extern void *sRakuRakuWcmCallback;

s32 WCM_Init(u32 a, u32 b);
s32 WCM_StartupAsync(W25WmBuf *a, void (*cb)(void *));
void RakuRaku_WcmNotify(void *arg);

BOOL RakuRaku_WcmStartup(void *cb, u8 *buf, u32 size) {
    u32 e = OS_DisableInterrupts();
    W25WmBuf *p = (W25WmBuf *)(((u32)buf + 0x63) & ~3);
    u32 q;
    sRakuRaku.f28 = buf;
    sRakuRaku.f8 = p;
    q = ((u32)p + 0x2f) & ~0x1f;
    sRakuRaku.f3c = q;
    q = (q + 0x231f) & ~0x1f;
    sRakuRaku.f4c = (void *)q;
    q = (q + 0xdf) & ~0x1f;
    p->f4 = q;
    sRakuRaku.f8->f8 = (u32)(buf + size) - sRakuRaku.f8->f4;
    sRakuRaku.f8->fc = 0;
    sRakuRaku.f8->f0 = 3;
    sRakuRakuWcmCallback = cb;
    if (sRakuRaku.f2c == 0) {
        if (WCM_Init(sRakuRaku.f3c, 0x2300) != 0) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        sRakuRaku.f2c = 1;
    }
    if (sRakuRaku.f2c == 1) {
        if (WCM_StartupAsync(sRakuRaku.f8, RakuRaku_WcmNotify) != 3) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        sRakuRaku.f2c = 4;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
