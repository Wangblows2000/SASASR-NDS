#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f4fc[];

typedef struct {
    u32 ip;
    u16 port;
    void *p8;
} UnkEnt_0209e4e8;

s32 gsUdpRemotePeerCompare(const void *a, const void *b);

s32 gsUdpEngineGetPeerState(u32 ip, u16 port, s32 *out) {
    W34Nn *nn = gsUdpEngineGetEngine();
    UnkEnt_0209e4e8 key;
    s32 idx;
    if (nn->init == 0) {
        gsDebugFormat(10, 3, 0xf, data_0210f4fc);
        *out = 3;
        return 11;
    }
    key.ip = ip;
    key.port = port;
    idx = ArraySearch(nn->list4, &key, gsUdpRemotePeerCompare, 0, 0);
    if (idx == -1) {
        *out = 3;
        return 0;
    }
    *out = gt2GetConnectionState(((UnkEnt_0209e4e8 *)ArrayNth(nn->list4, idx))->p8);
    return 0;
}

#pragma thumb reset
