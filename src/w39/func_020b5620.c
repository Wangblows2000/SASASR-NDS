#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void func_020d8054(void *alarm);
void func_020d7fc0(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void func_020b56dc(void *arg);

void func_020b5620(int st) {
    int en = func_020d83fc();
    if (data_02121b7c.ctx->state == 9 && st != 9) {
        func_020d8054(data_02121b7c.ctx->alarm);
    }
    if (data_02121b7c.ctx->state != 11) {
        data_02121b7c.ctx->state = st;
    }
    if (st == 9) {
        func_020d8054(data_02121b7c.ctx->alarm);
        func_020d7fc0(data_02121b7c.ctx->alarm, 0x022f5341, func_020b56dc, 0);
    }
    func_020d8410(en);
}

#pragma thumb reset
