#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);

void *func_020b5bc0(u16 *out) {
    void *r = 0;
    u16 v = 0;
    W39Ctx *ctx = func_020b5490();
    int en = func_020d83fc();
    if (ctx != 0 && ctx->state == 9 && ctx->f12dd == 0) {
        r = ctx->f12ec;
        v = ctx->f12ea;
    }
    func_020d8410(en);
    if (out != 0) {
        *out = v;
    }
    return r;
}

#pragma thumb reset
