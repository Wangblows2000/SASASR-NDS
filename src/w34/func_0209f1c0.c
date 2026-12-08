#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

s32 func_0209bdc8(s32 sock, const char *data, s32 len, s32 flags);
s32 func_0209be4c(s32 sock);

s32 func_0209f1c0(W34GConn *c, const char *data, s32 len) {
    s32 rc;
    s32 e;
    if (data == 0 || len == 0) {
        return 0;
    }
    rc = func_0209bdc8(c->sock, data, len, 0);
    if (rc == -1) {
        e = func_0209be4c(c->sock);
        if (e == -6 || e == -26 || e == -76) {
            return 0;
        }
        c->failed = 1;
        c->err = 5;
        c->sockErr = e;
        return -1;
    }
    if (c->state == 6 && c->unk17C == 0) {
        c->sent += rc;
    }
    return rc;
}

#pragma thumb reset
