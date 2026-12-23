#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

int WcmWmCleanup(void);

int WCM_CleanupAsync(void) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = wcmw.ctx;
    int r;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (ctx->state) {
    case 4:
        OS_RestoreInterrupts(en);
        return 2;
    case 1:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    case 3:
        break;
    }
    if (ctx->f12df == 1) {
        r = WcmWmCleanup();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
