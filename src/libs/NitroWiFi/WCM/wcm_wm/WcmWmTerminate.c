#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *WCMi_GetSystemWork(void);
u16 *WMi_GetStatusAddress(void);
void DC_InvalidateRange(void *p, u32 n);
int WM_Finish(void);
int WM_Disable(void (*cb)(void *));
int WM_PowerOff(void (*cb)(void *));
int WM_Reset(void (*cb)(void *));
void WcmWmcbCommon(void *arg);
void WcmWcmbReset(void *arg);
void WcmSetPhase(int s);

int WcmWmTerminate(void) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    u16 *p = WMi_GetStatusAddress();
    int r;
    DC_InvalidateRange(p, 2);
    switch (*p) {
    case 0:
        r = WM_Finish();
        if (r == 0) {
            WcmSetPhase(1);
            ctx->f12da = 0;
            return 0;
        }
        break;
    case 1:
        r = WM_Disable(WcmWmcbCommon);
        break;
    case 2:
        r = WM_PowerOff(WcmWmcbCommon);
        break;
    default:
        ctx->f12dd = 1;
        r = WM_Reset(WcmWcmbReset);
        break;
    }
    switch (r) {
    case 2:
        WcmSetPhase(13);
        ctx->f12da = 9;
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
