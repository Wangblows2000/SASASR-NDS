#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x22e8];
    u16 f22e8;
} UnkCtxExt_020b6808;

W39Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b6218(void);
void func_020b55c0(int a, void *b, int c, int d);

void func_020b6808(u16 *m) {
    W39Ctx *ctx = func_020b5490();
    switch (m[1]) {
    case 0:
        if (ctx->state == 12) {
            func_020b5620(10);
            func_020b6218();
            return;
        }
        ((UnkCtxExt_020b6808 *)ctx)->f22e8 = 0;
        func_020b5620(3);
        func_020b55c0(0, ctx->f12e0, 0, 0x481);
        break;
    case 1:
    case 3:
        func_020b5620(10);
        func_020b6218();
        break;
    case 2:
    case 4:
    default:
        func_020b5620(11);
        func_020b55c0(7, ctx->f12e0, 0, 0x493);
        break;
    }
}

#pragma thumb reset
