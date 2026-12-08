#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x130e];
    u16 f130e;
    u16 f1310;
} UnkCtxExt_020b6008;

W39Ctx *func_020b5490(void);
int func_020dfd64(void (*cb)(void *), u16 a, int b, u16 c, u16 d);
void func_020b62a8(void *arg);
void func_020b5620(int s);

int func_020b6008(void) {
    W39Ctx *ctx = func_020b5490();
    if (ctx->state == 3) {
        ((UnkCtxExt_020b6008 *)ctx)->f1310 = ((UnkCtxExt_020b6008 *)ctx)->f130e | 3;
    }
    switch (func_020dfd64(func_020b62a8, 0xffff, 0x50, 0xffff, 0xffff)) {
    case 2:
        func_020b5620(8);
        ctx->f12da = 5;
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
