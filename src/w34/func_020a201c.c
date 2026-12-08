#include <nitro/types.h>
#include "w34/hconn.h"

#pragma thumb on

extern char data_0210fcd4[];
extern char *data_0212100c;
extern char data_0210fce4[];

u32 func_0209be34(const char *s);
s32 func_0209c0e4(const char *host, s32 *handle);

void func_020a201c(W34HConn *c) {
    char *host;
    if (c->dns != 0) {
        c->state = 2;
        func_0209ef70(c, 0, 0);
        return;
    }
    func_0209c578(8, 3, 0x10, data_0210fcd4);
    host = c->proxy;
    if (host == 0) {
        host = data_0212100c;
        if (host == 0) {
            host = c->host;
        }
    }
    c->ip = func_0209be34(host);
    if (c->ip == (u32)-1 && func_0209c0e4(host, &c->dns) == -1) {
        func_0209c578(8, 3, 1, data_0210fce4);
        c->dns = 0;
        c->failed = 1;
        c->err = 4;
        return;
    }
    if (c->ip == (u32)-1) {
        c->state = 2;
        func_0209ef70(c, 0, 0);
        return;
    }
    c->state = 3;
    func_0209ef70(c, 0, 0);
}

#pragma thumb reset
