#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

s32 GSISocketSelect(s32 sock, s32 *rd, s32 *wr, s32 *ex);
s32 GOAGetLastError(s32 sock);
s32 ghiDoSend(W34GConn *c, const char *data, s32 len);

BOOL ghiSendBufferedData(W34GConn *c) {
    s32 wr;
    s32 ex;
    s32 rc;
    s32 n;
    do {
        rc = GSISocketSelect(c->sock, 0, &wr, &ex);
        if (rc == -1 || (rc == 1 && ex != 0)) {
            c->failed = 1;
            c->err = 5;
            c->sockErr = (rc == -1) ? GOAGetLastError(c->sock) : 0;
            return FALSE;
        }
        if (rc < 1 || wr == 0) {
            return TRUE;
        }
        n = ghiDoSend(c, c->send.data + c->send.pos, c->send.len - c->send.pos);
        if (n == -1) {
            return FALSE;
        }
        c->send.pos += n;
    } while (c->send.pos < c->send.len);
    return TRUE;
}

#pragma thumb reset
