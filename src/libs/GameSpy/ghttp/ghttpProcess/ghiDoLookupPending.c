#include <nitro/types.h>
#include "w34/hconn.h"

#pragma thumb on

extern char data_0210fcfc[];
extern char data_0210fd18[];

u32 gsiGetResolvedIP(s32 handle);

void ghiDoLookupPending(W34HConn *c) {
    c->ip = gsiGetResolvedIP(c->dns);
    if (c->ip == (u32)-1) {
        gsDebugFormat(8, 3, 1, data_0210fcfc);
        c->dns = 0;
        c->failed = 1;
        c->err = 4;
        return;
    }
    if (c->ip == 0) {
        c->state = 2;
        ghiCallProgressCallback(c, 0, 0);
        return;
    }
    c->dns = 0;
    gsDebugFormat(8, 3, 0x10, data_0210fd18);
    c->state = 3;
    ghiCallProgressCallback(c, 0, 0);
}

#pragma thumb reset
