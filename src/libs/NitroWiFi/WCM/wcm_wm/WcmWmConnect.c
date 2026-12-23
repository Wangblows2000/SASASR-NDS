#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x130e];
    u16 f130e;
    u16 f1310;
} UnkCtxExt_020b6008;

W39Ctx *WCMi_GetSystemWork(void);
int WM_SetLifeTime(void (*cb)(void *), u16 a, int b, u16 c, u16 d);
void WcmWmcbCommon(void *arg);
void WcmSetPhase(int s);

int WcmWmConnect(void) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    if (ctx->state == 3) {
        ((UnkCtxExt_020b6008 *)ctx)->f1310 = ((UnkCtxExt_020b6008 *)ctx)->f130e | 3;
    }
    switch (WM_SetLifeTime(WcmWmcbCommon, 0xffff, 0x50, 0xffff, 0xffff)) {
    case 2:
        WcmSetPhase(8);
        ctx->f12da = 5;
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
