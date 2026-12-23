#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f328[];
extern char data_0210f34c[];
extern char data_0210f374[];

void gsUdpPingRoutingCB(void *addr, void *data) {
    W34Nn *nn = gsUdpEngineGetEngine();
    char buf[0x18];
    s32 n;
    s32 i;
    W34NnEnt *e;
    gsDebugFormat(10, 0, 0x10, data_0210f328, gt2AddressToString(gt2GetRemoteIP(addr), gt2GetRemotePort(addr), buf));
    n = ArrayLength(nn->list);
    for (i = 0; i < n; i++) {
        e = (W34NnEnt *)ArrayNth(nn->list, i);
        if (e->cb30 != 0) {
            gsDebugFormat(10, 0, 0x10, data_0210f34c);
            e->cb30(gt2GetRemoteIP(addr), gt2GetRemotePort(addr), data, e->param38);
            return;
        }
    }
    if (nn->cb18 != 0) {
        gsDebugFormat(10, 0, 0x10, data_0210f374);
        nn->cb18(gt2GetRemoteIP(addr), gt2GetRemotePort(addr), data, nn->param2c);
    }
}

#pragma thumb reset
