#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

s32 func_0209be58(s32 sock, s32 *rd, s32 *wr, s32 *ex);
s32 func_0209be4c(s32 sock);
s32 func_0209f1c0(W34GConn *c, const char *data, s32 len);

BOOL func_0209ee60(W34GConn *c) {
    s32 wr;
    s32 ex;
    s32 rc;
    s32 n;
    do {
        rc = func_0209be58(c->sock, 0, &wr, &ex);
        if (rc == -1 || (rc == 1 && ex != 0)) {
            c->failed = 1;
            c->err = 5;
            c->sockErr = (rc == -1) ? func_0209be4c(c->sock) : 0;
            return FALSE;
        }
        if (rc < 1 || wr == 0) {
            return TRUE;
        }
        n = func_0209f1c0(c, c->send.data + c->send.pos, c->send.len - c->send.pos);
        if (n == -1) {
            return FALSE;
        }
        c->send.pos += n;
    } while (c->send.pos < c->send.len);
    return TRUE;
}

#pragma thumb reset
