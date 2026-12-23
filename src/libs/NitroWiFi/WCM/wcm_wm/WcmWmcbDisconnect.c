#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x22e8];
    u16 f22e8;
} UnkCtxExt_020b6808;

W39Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmWmReset(void);
void WcmNotify(int a, void *b, int c, int d);

void WcmWmcbDisconnect(u16 *m) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    switch (m[1]) {
    case 0:
        if (ctx->state == 12) {
            WcmSetPhase(10);
            WcmWmReset();
            return;
        }
        ((UnkCtxExt_020b6808 *)ctx)->f22e8 = 0;
        WcmSetPhase(3);
        WcmNotify(0, ctx->f12e0, 0, 0x481);
        break;
    case 1:
    case 3:
        WcmSetPhase(10);
        WcmWmReset();
        break;
    case 2:
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, ctx->f12e0, 0, 0x493);
        break;
    }
}

#pragma thumb reset
