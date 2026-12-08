#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern void func_0208ae64(void *arg);
extern s32 func_020dfc28(void (*cb)(void *), void *a, void *b);

BOOL func_0208ae20(void) {
    void *a;
    s32 r;
    func_0208ad44(3);
    a = data_02120380.ctx->f13ac(data_02120380.ctx->f13c0, data_02120380.ctx);
    r = func_020dfc28(func_0208ae64, a, data_02120380.ctx->f13c0);
    if (r != 2) {
        func_0208ad94(r);
        func_0208ad44(9);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
