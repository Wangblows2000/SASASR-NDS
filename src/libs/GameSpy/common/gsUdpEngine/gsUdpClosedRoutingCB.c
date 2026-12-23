#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f208[];
extern char data_0210f230[];
extern char data_0210f26c[];

typedef struct UnkEnt_0209de1c {
    u8 pad0[0x24];
    void (*cb24)(u32 ip, u16 port, s32 reason, void *param); /* 0x24 */
    u8 pad28[0x38 - 0x28];
    void *param38;                                            /* 0x38 */
} UnkEnt_0209de1c;

typedef struct UnkKey_0209de1c {
    u8 pad0[8];
    void *conn;
} UnkKey_0209de1c;

s32 gsUdpRemotePeerCompare2(const void *a, const void *b);

void gsUdpClosedRoutingCB(void *conn, s32 reason) {
    W34Nn *nn = gsUdpEngineGetEngine();
    UnkKey_0209de1c key;
    char buf[24];
    s32 n;
    s32 i;
    UnkEnt_0209de1c *e;
    s32 idx;
    if (reason == 2 || reason == 3) {
        reason = 2;
    } else if (reason == 4) {
        reason = 3;
    }
    gsDebugFormat(10, 0, 0x10, data_0210f208, gt2AddressToString(gt2GetRemoteIP(conn), gt2GetRemotePort(conn), buf));
    i = 0;
    n = ArrayLength(nn->list);
    for (; i < n; i++) {
        e = (UnkEnt_0209de1c *)ArrayNth(nn->list, i);
        if (e->cb24 != NULL) {
            gsDebugFormat(10, 0, 0x10, data_0210f230);
            e->cb24(gt2GetRemoteIP(conn), gt2GetRemotePort(conn), reason, e->param38);
        }
    }
    if (nn->cb14 != NULL) {
        gsDebugFormat(10, 0, 0x10, data_0210f26c);
        ((void (*)(u32, u16, s32, void *))nn->cb14)(gt2GetRemoteIP(conn), gt2GetRemotePort(conn), reason, nn->param2c);
    }
    key.conn = conn;
    idx = ArraySearch(nn->list4, &key, gsUdpRemotePeerCompare2, 0, 0);
    if (idx != -1) {
        ArrayDeleteAt(nn->list4, idx);
    }
}

#pragma thumb reset
