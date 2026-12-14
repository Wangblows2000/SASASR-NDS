#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210fd30[];
extern s32 data_0210f6d0;
extern char *data_0212100c;
extern u16 data_02121008;

static inline u16 H(u16 port) { return (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)); }
void func_020a2138(W66Conn *c) {
    s32 rc;
    func_0209c578(8, 3, 0x10, data_0210fd30);
    if (c->sock == -1) {
        c->sock = func_0209bd00(2, 1, 0);
        if (c->sock == -1) {
            c->failed = 1;
            c->err = 5;
            c->sockErr = func_0209be4c(c->sock);
            return;
        }
        if (func_0209bef8(c->sock, 0) == 0) {
            c->failed = 1;
            c->err = 5;
            c->sockErr = func_0209be4c(c->sock);
            return;
        }
        if (c->unk158 != 0)
            func_0209bf74(c->sock, data_0210f6d0);
        W66SockAddrIn addr = {0};
        addr.family = 2;
        if (c->proxy != 0)
            addr.port = H(c->proxyPort);
        else if (data_0212100c != 0)
            addr.port = H(data_02121008);
        else
            addr.port = H(c->port);
        addr.addr = c->ip;
        if (func_0209bd68(c->sock, &addr, 8) == -1) {
            rc = func_0209be4c(c->sock);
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
    rc = func_0209be58(c->sock, 0, &wr, &ex);
    if (rc == -1 || (rc == 1 && ex != 0)) {
        c->failed = 1;
        c->err = 6;
        if (rc == -1)
            c->sockErr = func_0209be4c(c->sock);
        else
            c->sockErr = 0;
        return;
    }
    if (rc == 1 && wr != 0) {
        c->state = (c->unk194 == 0) ? 5 : 4;
        func_0209ef70(c, 0, 0);
    }
    }
}

#pragma thumb reset
