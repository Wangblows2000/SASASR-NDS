#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);
int func_020deb2c(void (*cb)(void *));
void func_020b62a8(void *arg);
void func_020b5620(int s);

int func_020b5f20(void) {
    W39Ctx *ctx = func_020b5490();
    switch (func_020deb2c(func_020b62a8)) {
    case 2:
        func_020b5620(4);
        ctx->f12da = 2;
        break;
    case 8:
        return 4;
    case 3:
    default:
        func_020b5620(11);
        return 7;
    }
    return 3;
}

#pragma thumb reset
