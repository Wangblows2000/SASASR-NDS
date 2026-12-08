#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern void func_0208b010(void *arg);
extern s32 func_020df0e8(void (*cb)(void *), void *a, u16 b, void *c, u16 d, s32 e);

BOOL func_0208afa8(void) {
    s32 r;
    UnkCtx_02120380 *c;
    if ((u32)(data_02120380.ctx->state - 4) <= 2) {
        return TRUE;
    }
    func_0208ad44(4);
    c = data_02120380.ctx;
    r = func_020df0e8(func_0208b010, c->f1060, (u16)c->f12a4, c->bssDesc, (u16)c->f12a0, 1);
    if (r != 2) {
        func_0208ad94(r);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
