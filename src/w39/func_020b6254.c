#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

W39Ctx *func_020b5490(void);
void func_020b5620(int s);
void func_020b6218(void);

void func_020b6254(u16 *m) {
    W39Ctx *ctx = func_020b5490();
    if (m[1] == 8 && m[2] == 0x16 && m[3] == 0x25) {
        switch (ctx->state) {
        case 8:
            func_020b5620(12);
            break;
        case 9:
        case 12:
            func_020b6218();
            break;
        case 10:
            func_020b5620(12);
            break;
        case 11:
            break;
        }
    }
}

#pragma thumb reset
