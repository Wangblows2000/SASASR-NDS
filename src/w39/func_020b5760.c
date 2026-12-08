#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);

BOOL func_020b5760(BOOL set) {
    int en = func_020d83fc();
    W39Ctx *ctx = func_020b5490();
    BOOL r;
    if (ctx == 0) {
        func_020d8410(en);
        return FALSE;
    }
    if (set) {
        r = ctx->f12dc != 0;
        ctx->f12dc = 1;
    } else {
        r = ctx->f12dc != 0;
        ctx->f12dc = 0;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
