#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210fe24[];
extern char data_0210fd98[];
extern char data_0210fe38[];

s32 ghiDoReceive(W66Conn *c, char *buf, s32 *len);
char *strstr(const char *s, const char *sub);
BOOL ghiParseStatus(W66Conn *c);

void ghiDoReceivingStatus(W66Conn *c) {
    char buf[0x400];
    s32 len;
    s32 rc;
    char *p;
    s32 n;
    gsDebugFormat(8, 3, 0x10, data_0210fe24);
    len = 0x400;
    rc = ghiDoReceive(c, buf, &len);
    if (rc == 3 || rc == 1)
        return;
    if (rc == 0) {
        if (c->unk194 != 0) {
            if (ghiAppendDataToBuffer(&c->recv, buf, len) == 0)
                return;
            if (ghiDecryptReceivedData(c) == 0) {
                c->failed = 1;
                c->err = 0x11;
                return;
            }
        } else {
            if (ghiAppendDataToBuffer(&c->hdr, buf, len) == 0)
                return;
        }
    }
    p = strstr(c->hdr.data, data_0210fd98);
    if (p != 0) {
        *p = 0;
        n = p - c->hdr.data;
        if (ghiParseStatus(c) == 0)
            return;
        c->hdrLen = n + 2;
        if (c->status == 100 && c->unk17c != 0) {
            c->unk17c = 0;
            ghiResetBuffer(&c->hdr);
            c->state = 6;
            ghiCallProgressCallback(c, 0, 0);
            gsDebugFormat(8, 0, 0x10, data_0210fe38);
            return;
        }
        c->state = 9;
        ghiCallProgressCallback(c, 0, 0);
        return;
    }
    if (rc == 2) {
        c->failed = 1;
        c->err = 7;
        c->sockErr = GOAGetLastError(c->sock);
    }
}

#pragma thumb reset
