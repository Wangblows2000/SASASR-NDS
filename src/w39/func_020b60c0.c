#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);
u16 *func_020de580(void);
void func_020d74f4(void *p, u32 n);
int func_020de0cc(void);
int func_020deadc(void (*cb)(void *));
int func_020deb2c(void (*cb)(void *));
int func_020deba4(void (*cb)(void *));
void func_020b62a8(void *arg);
void func_020b6a0c(void *arg);
void func_020b5620(int s);

int func_020b60c0(void) {
    W39Ctx *ctx = func_020b5490();
    u16 *p = func_020de580();
    int r;
    func_020d74f4(p, 2);
    switch (*p) {
    case 0:
        r = func_020de0cc();
        if (r == 0) {
            func_020b5620(1);
            ctx->f12da = 0;
            return 0;
        }
        break;
    case 1:
        r = func_020deadc(func_020b62a8);
        break;
    case 2:
        r = func_020deb2c(func_020b62a8);
        break;
    default:
        ctx->f12dd = 1;
        r = func_020deba4(func_020b6a0c);
        break;
    }
    switch (r) {
    case 2:
        func_020b5620(13);
        ctx->f12da = 9;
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
