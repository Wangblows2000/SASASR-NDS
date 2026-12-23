#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);

void *WCM_GetApMacAddress(void) {
    void *r = 0;
    W39Ctx *ctx = WCMi_GetSystemWork();
    int en = OS_DisableInterrupts();
    if (ctx != 0 && ctx->state == 9 && ctx->f12dd == 0) {
        r = ctx->f12e4;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
