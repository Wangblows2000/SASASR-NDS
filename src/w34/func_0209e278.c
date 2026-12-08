#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f3b4[];

BOOL func_0209e278(void *unused, u32 ip, u16 port, void *a, void *b) {
    W34Nn *nn = func_0209dd6c();
    char buf[0x18];
    BOOL ret;
    char *str;
    if (nn->cb28 != 0) {
        str = func_020af190(ip, port, buf);
        ret = FALSE;
        func_0209c578(10, 0, 0x10, data_0210f3b4, str);
        if (nn->cb28(ip, port, a, b, nn->param2c) != 0) {
            ret = TRUE;
        }
        return ret;
    }
    return FALSE;
}

#pragma thumb reset
