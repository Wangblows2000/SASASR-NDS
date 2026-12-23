#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);

void *WCM_GetApEssid(u16 *out) {
    void *r = 0;
    u16 v = 0;
    W39Ctx *ctx = WCMi_GetSystemWork();
    int en = OS_DisableInterrupts();
    if (ctx != 0 && ctx->state == 9 && ctx->f12dd == 0) {
        r = ctx->f12ec;
        v = ctx->f12ea;
    }
    OS_RestoreInterrupts(en);
    if (out != 0) {
        *out = v;
    }
    return r;
}

#pragma thumb reset
