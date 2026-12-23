#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210ff28[];

s32 ghiDoReceive(W66Conn *c, char *buf, s32 *len);
u32 current_time(void);
void *gsimalloc(u32 size);
void gsifree(void *p);
BOOL ghiProcessIncomingFileData(W66Conn *c, const char *buf, s32 len);

void ghiDoReceivingFile(W66Conn *c) {
    s32 len;
    s32 size;
    u32 start;
    u32 elapsed;
    char *buf;
    s32 rc;
    s32 n;
    start = current_time();
    elapsed = 0;
    gsDebugFormat(8, 3, 0x10, data_0210ff28);
    size = 0x2000;
    buf = gsimalloc(size);
    if (buf == 0) {
        c->failed = 1;
        c->err = 1;
        return;
    }
    while (c->failed == 0 && elapsed < c->timeout) {
        len = size;
        rc = ghiDoReceive(c, buf, &len);
        if (rc == 3 || rc == 1)
            break;
        if (rc == 2) {
            c->failed = 1;
            if (c->contentLen > 0 && c->recvLen < c->contentLen)
                c->err = 0xf;
            break;
        }
        if (c->unk194 != 0) {
            if (ghiAppendDataToBuffer(&c->recv, buf, len) == 0)
                break;
            c->hdr.len = c->hdr.pos;
            if (ghiDecryptReceivedData(c) == 0) {
                c->failed = 1;
                c->err = 0x11;
                break;
            }
            n = c->hdr.len - c->hdr.pos;
            if (n != 0) {
                if (ghiProcessIncomingFileData(c, c->hdr.data + c->hdr.pos, n) == 0)
                    break;
            }
        } else {
            if (ghiProcessIncomingFileData(c, buf, len) == 0)
                break;
        }
        elapsed = current_time() - start;
    }
    gsifree(buf);
}

#pragma thumb reset
