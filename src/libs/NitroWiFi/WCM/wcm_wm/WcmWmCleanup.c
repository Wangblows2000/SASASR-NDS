#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);
int WM_PowerOff(void (*cb)(void *));
void WcmWmcbCommon(void *arg);
void WcmSetPhase(int s);

int WcmWmCleanup(void) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    switch (WM_PowerOff(WcmWmcbCommon)) {
    case 2:
        WcmSetPhase(4);
        ctx->f12da = 2;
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
