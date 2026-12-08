#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void func_020b5620(int s);

int func_020b5108(void) {
    int en = func_020d83fc();
    if (data_02121b7c.ctx == 0) {
        func_020d8410(en);
        return 1;
    }
    switch (data_02121b7c.ctx->state) {
    case 6:
        func_020b5620(7);
        data_02121b7c.ctx->f12da = 4;
        break;
    case 7:
        func_020d8410(en);
        return 2;
    case 3:
        func_020d8410(en);
        return 0;
    default:
        func_020d8410(en);
        return 1;
    }
    func_020d8410(en);
    return 3;
}

#pragma thumb reset
