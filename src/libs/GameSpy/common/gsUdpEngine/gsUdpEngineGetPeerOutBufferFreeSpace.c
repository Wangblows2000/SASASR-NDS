#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f4fc[];

typedef struct {
    u32 ip;
    u16 port;
    void *p8;
} UnkEnt_0209ea3c;

s32 gsUdpRemotePeerCompare(const void *a, const void *b);
s32 gt2GetOutgoingBufferFreeSpace(void *p);

s32 gsUdpEngineGetPeerOutBufferFreeSpace(u32 ip, u16 port) {
    W34Nn *nn = gsUdpEngineGetEngine();
    UnkEnt_0209ea3c key;
    s32 idx;
    s32 ret = 0;
    if (nn->init == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 0;
    }
    key.ip = ip;
    key.port = port;
    idx = ArraySearch(nn->list4, &key, gsUdpRemotePeerCompare, 0, 0);
    if (idx != -1) {
        ret = gt2GetOutgoingBufferFreeSpace(((UnkEnt_0209ea3c *)ArrayNth(nn->list4, idx))->p8);
        return ret;
    }
    return ret;
}

#pragma thumb reset
