#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f328[];
extern char data_0210f34c[];
extern char data_0210f374[];

void func_0209e0c0(void *addr, void *data) {
    W34Nn *nn = func_0209dd6c();
    char buf[0x18];
    s32 n;
    s32 i;
    W34NnEnt *e;
    func_0209c578(10, 0, 0x10, data_0210f328, func_020af190(func_020ad750(addr), func_020ad754(addr), buf));
    n = func_0209ae5c(nn->list);
    for (i = 0; i < n; i++) {
        e = (W34NnEnt *)func_0209ae60(nn->list, i);
        if (e->cb30 != 0) {
            func_0209c578(10, 0, 0x10, data_0210f34c);
            e->cb30(func_020ad750(addr), func_020ad754(addr), data, e->param38);
            return;
        }
    }
    if (nn->cb18 != 0) {
        func_0209c578(10, 0, 0x10, data_0210f374);
        nn->cb18(func_020ad750(addr), func_020ad754(addr), data, nn->param2c);
    }
}

#pragma thumb reset
