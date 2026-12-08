#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f4fc[];

typedef struct {
    u32 ip;
    u16 port;
    void *p8;
} UnkEnt_0209ea3c;

s32 func_0209dd9c(const void *a, const void *b);
s32 func_020ad764(void *p);

s32 func_0209ea3c(u32 ip, u16 port) {
    W34Nn *nn = func_0209dd6c();
    UnkEnt_0209ea3c key;
    s32 idx;
    s32 ret = 0;
    if (nn->init == 0) {
        func_0209c578(10, 0, 0xf, data_0210f4fc);
        return 0;
    }
    key.ip = ip;
    key.port = port;
    idx = func_0209af80(nn->list4, &key, func_0209dd9c, 0, 0);
    if (idx != -1) {
        ret = func_020ad764(((UnkEnt_0209ea3c *)func_0209ae60(nn->list4, idx))->p8);
        return ret;
    }
    return ret;
}

#pragma thumb reset
