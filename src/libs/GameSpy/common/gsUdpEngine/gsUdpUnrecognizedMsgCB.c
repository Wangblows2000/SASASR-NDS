#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f3b4[];

BOOL gsUdpUnrecognizedMsgCB(void *unused, u32 ip, u16 port, void *a, void *b) {
    W34Nn *nn = gsUdpEngineGetEngine();
    char buf[0x18];
    BOOL ret;
    char *str;
    if (nn->cb28 != 0) {
        str = gt2AddressToString(ip, port, buf);
        ret = FALSE;
        gsDebugFormat(10, 0, 0x10, data_0210f3b4, str);
        if (nn->cb28(ip, port, a, b, nn->param2c) != 0) {
            ret = TRUE;
        }
        return ret;
    }
    return FALSE;
}

#pragma thumb reset
