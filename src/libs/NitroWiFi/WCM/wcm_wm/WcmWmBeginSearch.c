#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x22a0];
    void *f22a0;
    u16 f22a4;
    u8 pad22a6[0x22e4 - 0x22a6];
    s32 f22e4;
} UnkCtxExt_020b5f64;

W39Ctx *WCMi_GetSystemWork(void);
void WcmEditScanExParam(void *a, void *b, void *c);
void DC_InvalidateRange(void *p, u16 n);
int WM_StartScanEx(void (*cb)(void *), void *arg);
void WcmWmcbScanEx(void *arg);
void WcmSetPhase(int s);

int WcmWmBeginSearch(void *a, void *b, void *c) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    switch (ctx->state) {
    case 5:
        WcmEditScanExParam(a, b, c);
        return 2;
    case 6:
        WcmEditScanExParam(a, b, c);
        return 0;
    default:
        return 1;
    case 3:
        break;
    }
    WcmEditScanExParam(a, b, c);
    DC_InvalidateRange(((UnkCtxExt_020b5f64 *)ctx)->f22a0, ((UnkCtxExt_020b5f64 *)ctx)->f22a4);
    ((UnkCtxExt_020b5f64 *)ctx)->f22e4++;
    switch (WM_StartScanEx(WcmWmcbScanEx, &((UnkCtxExt_020b5f64 *)ctx)->f22a0)) {
    case 2:
        WcmSetPhase(5);
        ctx->f12da = 3;
        return 3;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
}

#pragma thumb reset
