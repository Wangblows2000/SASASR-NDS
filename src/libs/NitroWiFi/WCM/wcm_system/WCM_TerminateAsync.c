#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void WcmSetPhase(int s);
int WcmWmTerminate(void);

int WCM_TerminateAsync(void) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = wcmw.ctx;
    int r = 0;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (ctx->state) {
    case 13:
        OS_RestoreInterrupts(en);
        return 2;
    case 1:
        OS_RestoreInterrupts(en);
        return r;
    case 6:
        WcmSetPhase(13);
        wcmw.ctx->f12da = 9;
        OS_RestoreInterrupts(en);
        return 3;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    case 3:
    case 9:
    case 12:
        break;
    }
    if (ctx->f12dd == 1) {
        WcmSetPhase(13);
        wcmw.ctx->f12da = 9;
    } else if (ctx->f12df == 1) {
        r = WcmWmTerminate();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
