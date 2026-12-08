#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x22a0];
    void *f22a0;
    u16 f22a4;
    u8 pad22a6[0x22e4 - 0x22a6];
    s32 f22e4;
} UnkCtxExt_020b5f64;

W39Ctx *func_020b5490(void);
void func_020b6bfc(void *a, void *b, void *c);
void func_020d74f4(void *p, u16 n);
int func_020ded24(void (*cb)(void *), void *arg);
void func_020b6488(void *arg);
void func_020b5620(int s);

int func_020b5f64(void *a, void *b, void *c) {
    W39Ctx *ctx = func_020b5490();
    switch (ctx->state) {
    case 5:
        func_020b6bfc(a, b, c);
        return 2;
    case 6:
        func_020b6bfc(a, b, c);
        return 0;
    default:
        return 1;
    case 3:
        break;
    }
    func_020b6bfc(a, b, c);
    func_020d74f4(((UnkCtxExt_020b5f64 *)ctx)->f22a0, ((UnkCtxExt_020b5f64 *)ctx)->f22a4);
    ((UnkCtxExt_020b5f64 *)ctx)->f22e4++;
    switch (func_020ded24(func_020b6488, &((UnkCtxExt_020b5f64 *)ctx)->f22a0)) {
    case 2:
        func_020b5620(5);
        ctx->f12da = 3;
        return 3;
    case 8:
        return 4;
    case 3:
    default:
        func_020b5620(11);
        return 7;
    }
}

#pragma thumb reset
