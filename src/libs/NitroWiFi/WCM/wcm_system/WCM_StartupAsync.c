#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

int WcmConfigure(void *a, void *b);
BOOL WM_GetAllowedChannel(int x);
int WcmWmStartup(void);

int WCM_StartupAsync(void *a, void *b) {
    int en = OS_DisableInterrupts();
    int x;
    int r;
    if (wcmw.ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (wcmw.ctx->state) {
    case 1:
        x = WcmConfigure(a, b);
        break;
    case 2:
        OS_RestoreInterrupts(en);
        return 2;
    case 3:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (!WM_GetAllowedChannel(x)) {
        return 5;
    }
    if (wcmw.ctx->f12df == 1) {
        r = WcmWmStartup();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
