#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void WcmSetPhase(int s);
int WcmWmDisconnect(void);

int WCM_DisconnectAsync(void) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = wcmw.ctx;
    int r = 0;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (ctx->state) {
    case 10:
        OS_RestoreInterrupts(en);
        return 2;
    case 3:
        OS_RestoreInterrupts(en);
        return r;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    case 9:
        break;
    }
    if (ctx->f12dd == 1) {
        WcmSetPhase(10);
        wcmw.ctx->f12da = 6;
    } else if (ctx->f12df == 1) {
        r = WcmWmDisconnect();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
