#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);

void *func_020b5b8c(void) {
    void *r = 0;
    W39Ctx *ctx = func_020b5490();
    int en = func_020d83fc();
    if (ctx != 0 && ctx->state == 9 && ctx->f12dd == 0) {
        r = ctx->f12e4;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
