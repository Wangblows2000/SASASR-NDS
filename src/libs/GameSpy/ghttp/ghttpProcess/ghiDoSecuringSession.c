#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210fd3c[];

s32 ghiDoReceive(W66Conn *c, char *buf, s32 *len);

void ghiDoSecuringSession(W66Conn *c) {
    char buf[0x401];
    s32 len;
    s32 rc;
    if (c->unk198 == 0) {
        gsDebugFormat(8, 3, 0x10, data_0210fd3c);
        if (c->cb1a0(c, c->unk190) == 3) {
            c->failed = 1;
            c->err = 0x11;
            return;
        }
    }
    if (c->send.pos < c->send.len) {
        if (ghiSendBufferedData(c) == 0)
            return;
        if (c->send.pos < c->send.len)
            return;
        ghiResetBuffer(&c->send);
    }
    len = 0x401;
    rc = ghiDoReceive(c, buf, &len);
    if (rc == 2 || rc == 3) {
        c->failed = 1;
        c->err = 0x11;
        return;
    }
    if (rc != 0)
        return;
    if (ghiAppendDataToBuffer(&c->recv, buf, len) == 0)
        return;
    if (ghiDecryptReceivedData(c) == 0) {
        c->failed = 1;
        c->err = 0x11;
        return;
    }
    if (c->unk19c != 0) {
        c->state = 5;
        ghiCallProgressCallback(c, 0, 0);
    }
}

#pragma thumb reset
