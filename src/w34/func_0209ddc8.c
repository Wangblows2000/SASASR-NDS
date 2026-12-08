#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f1c8[];

void func_0209ddc8(void) {
    s32 n;
    s32 i;
    W34Nn *nn;
    W34NnEnt *e;
    nn = func_0209dd6c();
    func_0209c578(10, 0, 0x10, data_0210f1c8);
    if (nn->cb24 != 0) {
        nn->cb24(3, nn->param2c);
    }
    n = func_0209ae5c(nn->list);
    for (i = 0; i < n; i++) {
        e = (W34NnEnt *)func_0209ae60(nn->list, i);
        if (e->cb34 != 0) {
            e->cb34(3, e->param38);
        }
    }
}

#pragma thumb reset
