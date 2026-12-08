#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

int func_020b5f20(void);

int func_020b5044(void) {
    int en = func_020d83fc();
    W39Ctx *ctx = data_02121b7c.ctx;
    int r;
    if (ctx == 0) {
        func_020d8410(en);
        return 1;
    }
    switch (ctx->state) {
    case 4:
        func_020d8410(en);
        return 2;
    case 1:
        func_020d8410(en);
        return 0;
    default:
        func_020d8410(en);
        return 1;
    case 3:
        break;
    }
    if (ctx->f12df == 1) {
        r = func_020b5f20();
    } else {
        r = 7;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
