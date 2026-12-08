#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f4fc[];

typedef struct {
    u32 ip;
    u16 port;
    void *p8;
} UnkEnt_0209e4e8;

s32 func_0209dd9c(const void *a, const void *b);

s32 func_0209e4e8(u32 ip, u16 port, s32 *out) {
    W34Nn *nn = func_0209dd6c();
    UnkEnt_0209e4e8 key;
    s32 idx;
    if (nn->init == 0) {
        func_0209c578(10, 3, 0xf, data_0210f4fc);
        *out = 3;
        return 11;
    }
    key.ip = ip;
    key.port = port;
    idx = func_0209af80(nn->list4, &key, func_0209dd9c, 0, 0);
    if (idx == -1) {
        *out = 3;
        return 0;
    }
    *out = func_020ad734(((UnkEnt_0209e4e8 *)func_0209ae60(nn->list4, idx))->p8);
    return 0;
}

#pragma thumb reset
