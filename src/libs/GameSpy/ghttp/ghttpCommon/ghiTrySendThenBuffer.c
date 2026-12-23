#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

BOOL ghiEncryptDataToBuffer(W34GBuf *b, const char *s, s32 n);
BOOL ghiSendBufferedData(W34GConn *c);
void ghiResetBuffer(W34GBuf *b);
s32 ghiDoSend(W34GConn *c, const char *data, s32 len);

s32 ghiTrySendThenBuffer(W34GConn *c, const char *data, s32 len) {
    s32 n = 0;
    if (c->unk194 != 0 && c->unk19C == 1) {
        if (!ghiEncryptDataToBuffer(&c->send, data, len)) {
            return 0;
        }
        if (!ghiSendBufferedData(c)) {
            return 0;
        }
        if (c->send.pos >= c->send.len) {
            ghiResetBuffer(&c->send);
            return 1;
        }
        return 2;
    }
    if (c->send.pos >= c->send.len) {
        n = ghiDoSend(c, data, len);
        if (n == -1) {
            return 0;
        }
        if (n == len) {
            return 1;
        }
    }
    if (!ghiAppendDataToBuffer(&c->send, data + n, len - n)) {
        return 0;
    }
    return 2;
}

#pragma thumb reset
