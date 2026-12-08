#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);

u32 func_020b5724(void) {
    int en = func_020d83fc();
    W39Ctx *ctx = func_020b5490();
    u32 r = 0;
    if (ctx == 0) {
        func_020d8410(en);
        return r;
    }
    if (ctx->f12c4 != 0 && ctx->f12c8 > 12) {
        r = *(u32 *)ctx->f12c4;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
