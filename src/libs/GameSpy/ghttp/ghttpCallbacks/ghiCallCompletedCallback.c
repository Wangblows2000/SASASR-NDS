#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f6b8[];

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void ghiCallCompletedCallback(W34GConn *c) {
    W34GConnCb cb;
    char *buf;
    s32 r;
    if (c->err != 0) {
        gsDebugFormat(8, 0, 2, data_0210f6b8, c->sockErr);
    }
    cb = c->cb;
    if (cb != 0) {
        if (c->unkC == 0) {
            buf = c->recvData;
        } else {
            buf = 0;
        }
        r = cb(c->req, c->err, buf, c->recvLen, c->param);
        if (buf != 0 && r == 0) {
            c->unk100 = 1;
        }
    }
}

#pragma thumb reset
