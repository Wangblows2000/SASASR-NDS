#include <nitro/types.h>
#include "w34/hconn.h"

#pragma thumb on

extern char data_0210fcd4[];
extern char *ghiProxyAddress;
extern char data_0210fce4[];

u32 inet_addr(const char *s);
s32 gsiStartResolvingThread(const char *host, s32 *handle);

void ghiDoHostLookup(W34HConn *c) {
    char *host;
    if (c->dns != 0) {
        c->state = 2;
        ghiCallProgressCallback(c, 0, 0);
        return;
    }
    gsDebugFormat(8, 3, 0x10, data_0210fcd4);
    host = c->proxy;
    if (host == 0) {
        host = ghiProxyAddress;
        if (host == 0) {
            host = c->host;
        }
    }
    c->ip = inet_addr(host);
    if (c->ip == (u32)-1 && gsiStartResolvingThread(host, &c->dns) == -1) {
        gsDebugFormat(8, 3, 1, data_0210fce4);
        c->dns = 0;
        c->failed = 1;
        c->err = 4;
        return;
    }
    if (c->ip == (u32)-1) {
        c->state = 2;
        ghiCallProgressCallback(c, 0, 0);
        return;
    }
    c->state = 3;
    ghiCallProgressCallback(c, 0, 0);
}

#pragma thumb reset
