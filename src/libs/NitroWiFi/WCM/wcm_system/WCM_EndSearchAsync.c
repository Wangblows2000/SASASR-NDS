#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void WcmSetPhase(int s);

int WCM_EndSearchAsync(void) {
    int en = OS_DisableInterrupts();
    if (wcmw.ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (wcmw.ctx->state) {
    case 6:
        WcmSetPhase(7);
        wcmw.ctx->f12da = 4;
        break;
    case 7:
        OS_RestoreInterrupts(en);
        return 2;
    case 3:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    }
    OS_RestoreInterrupts(en);
    return 3;
}

#pragma thumb reset
