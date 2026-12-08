#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void func_020b5620(int s);
int func_020b60c0(void);

int func_020b52fc(void) {
    int en = func_020d83fc();
    W39Ctx *ctx = data_02121b7c.ctx;
    int r = 0;
    if (ctx == 0) {
        func_020d8410(en);
        return 1;
    }
    switch (ctx->state) {
    case 13:
        func_020d8410(en);
        return 2;
    case 1:
        func_020d8410(en);
        return r;
    case 6:
        func_020b5620(13);
        data_02121b7c.ctx->f12da = 9;
        func_020d8410(en);
        return 3;
    default:
        func_020d8410(en);
        return 1;
    case 3:
    case 9:
    case 12:
        break;
    }
    if (ctx->f12dd == 1) {
        func_020b5620(13);
        data_02121b7c.ctx->f12da = 9;
    } else if (ctx->f12df == 1) {
        r = func_020b60c0();
    } else {
        r = 7;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
