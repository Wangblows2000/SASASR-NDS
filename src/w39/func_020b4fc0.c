#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

int func_020b549c(void *a, void *b);
BOOL func_020de874(int x);
int func_020b5e58(void);

int func_020b4fc0(void *a, void *b) {
    int en = func_020d83fc();
    int x;
    int r;
    if (data_02121b7c.ctx == 0) {
        func_020d8410(en);
        return 1;
    }
    switch (data_02121b7c.ctx->state) {
    case 1:
        x = func_020b549c(a, b);
        break;
    case 2:
        func_020d8410(en);
        return 2;
    case 3:
        func_020d8410(en);
        return 0;
    default:
        func_020d8410(en);
        return 1;
    }
    if (!func_020de874(x)) {
        return 5;
    }
    if (data_02121b7c.ctx->f12df == 1) {
        r = func_020b5e58();
    } else {
        r = 7;
    }
    func_020d8410(en);
    return r;
}

#pragma thumb reset
