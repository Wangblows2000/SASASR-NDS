#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);

BOOL WCM_LockApList(BOOL set) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = WCMi_GetSystemWork();
    BOOL r;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return FALSE;
    }
    if (set) {
        r = ctx->f12dc != 0;
        ctx->f12dc = 1;
    } else {
        r = ctx->f12dc != 0;
        ctx->f12dc = 0;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
