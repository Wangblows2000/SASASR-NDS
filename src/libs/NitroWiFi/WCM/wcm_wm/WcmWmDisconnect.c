#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);
int WM_EndDCF(void (*cb)(void *));
void WcmWmcbEndDCF(void *arg);
void WcmSetPhase(int s);

int WcmWmDisconnect(void) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    switch (WM_EndDCF(WcmWmcbEndDCF)) {
    case 2:
        WcmSetPhase(10);
        ctx->f12da = 6;
        break;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
    return 3;
}

#pragma thumb reset
