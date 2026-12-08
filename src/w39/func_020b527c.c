#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void func_020b5620(int s);
int func_020b607c(void);

int func_020b527c(void) {
    int en = func_020d83fc();
    W39Ctx *ctx = data_02121b7c.ctx;
    int r = 0;
    if (ctx == 0) {
        func_020d8410(en);
        return 1;
    }
    switch (ctx->state) {
    case 10:
        func_020d8410(en);
        return 2;
    case 3:
        func_020d8410(en);
        return r;
    default:
        func_020d8410(en);
        return 1;
    case 9:
        break;
    }
    if (ctx->f12dd == 1) {
        func_020b5620(10);
        data_02121b7c.ctx->f12da = 6;
    } else if (ctx->f12df == 1) {
        r = func_020b607c();
    } else {
        r = 7;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
