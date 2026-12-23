#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210fd30[];
extern s32 ghiThrottleBufferSize;
extern char *ghiProxyAddress;
extern u16 ghiProxyPort;

static inline u16 H(u16 port) { return (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)); }
void ghiDoConnecting(W66Conn *c) {
    s32 rc;
    gsDebugFormat(8, 3, 0x10, data_0210fd30);
    if (c->sock == -1) {
        c->sock = socket(2, 1, 0);
        if (c->sock == -1) {
            c->failed = 1;
            c->err = 5;
            c->sockErr = GOAGetLastError(c->sock);
            return;
        }
        if (SetSockBlocking(c->sock, 0) == 0) {
            c->failed = 1;
            c->err = 5;
            c->sockErr = GOAGetLastError(c->sock);
            return;
        }
        if (c->unk158 != 0)
            SetReceiveBufferSize(c->sock, ghiThrottleBufferSize);
        W66SockAddrIn addr = {0};
        addr.family = 2;
        if (c->proxy != 0)
            addr.port = H(c->proxyPort);
        else if (ghiProxyAddress != 0)
            addr.port = H(ghiProxyPort);
        else
            addr.port = H(c->port);
        addr.addr = c->ip;
        if (connect(c->sock, &addr, 8) == -1) {
            rc = GOAGetLastError(c->sock);
            if (rc != -6 && rc != -26 && rc != -76) {
                c->failed = 1;
                c->err = 6;
                c->sockErr = rc;
                return;
            }
        }
    }
    {
    s32 wr;
    s32 ex;
    rc = GSISocketSelect(c->sock, 0, &wr, &ex);
    if (rc == -1 || (rc == 1 && ex != 0)) {
        c->failed = 1;
        c->err = 6;
        if (rc == -1)
            c->sockErr = GOAGetLastError(c->sock);
        else
            c->sockErr = 0;
        return;
    }
    if (rc == 1 && wr != 0) {
        c->state = (c->unk194 == 0) ? 5 : 4;
        ghiCallProgressCallback(c, 0, 0);
    }
    }
}

#pragma thumb reset
