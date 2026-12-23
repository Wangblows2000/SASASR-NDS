#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);

u32 WCM_CountApList(void) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = WCMi_GetSystemWork();
    u32 r = 0;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return r;
    }
    if (ctx->f12c4 != 0 && ctx->f12c8 > 12) {
        r = *(u32 *)ctx->f12c4;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
