#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);
int func_020df398(void (*cb)(void *));
void func_020b6948(void *arg);
void func_020b5620(int s);

int func_020b607c(void) {
    W39Ctx *ctx = func_020b5490();
    switch (func_020df398(func_020b6948)) {
    case 2:
        func_020b5620(10);
        ctx->f12da = 6;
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
