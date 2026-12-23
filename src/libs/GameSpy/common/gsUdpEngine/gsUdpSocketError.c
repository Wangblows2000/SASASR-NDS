#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f1c8[];

void gsUdpSocketError(void) {
    s32 n;
    s32 i;
    W34Nn *nn;
    W34NnEnt *e;
    nn = gsUdpEngineGetEngine();
    gsDebugFormat(10, 0, 0x10, data_0210f1c8);
    if (nn->cb24 != 0) {
        nn->cb24(3, nn->param2c);
    }
    n = ArrayLength(nn->list);
    for (i = 0; i < n; i++) {
        e = (W34NnEnt *)ArrayNth(nn->list, i);
        if (e->cb34 != 0) {
            e->cb34(3, e->param38);
        }
    }
}

#pragma thumb reset
