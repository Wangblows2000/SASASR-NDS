#include <nitro/types.h>
#include "w96/hreq.h"

#pragma thumb on

extern const char data_0210fd50[];
extern const char data_0210fd64[];
extern const char data_0210fd6c[];
extern const char data_0210fd74[];
extern s32 ghiProxyAddress;
extern const char data_0210fd7c[];
extern const char data_0210fd88[];
extern const char data_0210fd90[];
extern const char data_0210fd98[];
extern const char data_0210fd9c[];
extern const char data_0210fda8[];
extern const char data_0210fdb8[];
extern const char data_0210fdc4[];
extern const char data_0210fdd0[];
extern const char data_0210fdd8[];
extern const char data_0210fddc[];
extern const char data_0210fdec[];

char *ghiPostGetContentType(W96HReq *c);

void ghiDoSendingRequest(W96HReq *c) {
    char tmp[16];
    W96Buf *b;
    const char *m;

    gsDebugFormat(8, 3, 16, data_0210fd50);
    if (c->send.len == 0) {
        if (c->useSend2 == 0) {
            b = &c->send;
        } else {
            b = &c->send2;
        }
        if (c->post != NULL && c->rawPost == 0) {
            m = data_0210fd64;
        } else if (c->method == 3) {
            m = data_0210fd6c;
        } else {
            m = data_0210fd74;
        }
        ghiAppendDataToBuffer(b, m, 0);
        if (c->proxy != NULL || ghiProxyAddress != 0) {
            ghiAppendDataToBuffer(b, c->url, 0);
        } else {
            ghiAppendDataToBuffer(b, c->path, 0);
        }
        ghiAppendDataToBuffer(b, data_0210fd7c, 0);
        if (c->port == 80) {
            ghiAppendHeaderToBuffer(b, data_0210fd88, c->host);
        } else {
            ghiAppendDataToBuffer(b, data_0210fd90, 0);
            ghiAppendDataToBuffer(b, c->host, 0);
            ghiAppendCharToBuffer(b, ':');
            ghiAppendIntToBuffer(b, c->port);
            ghiAppendDataToBuffer(b, data_0210fd98, 2);
        }
        if (c->extraHdr == NULL || strstr(c->extraHdr, data_0210fd9c) == NULL) {
            ghiAppendHeaderToBuffer(b, data_0210fd9c, data_0210fda8);
        }
        if (c->keepAlive != 0) {
            ghiAppendHeaderToBuffer(b, data_0210fdb8, data_0210fdc4);
        } else {
            ghiAppendHeaderToBuffer(b, data_0210fdb8, data_0210fdd0);
        }
        if (c->post != NULL && c->rawPost == 0) {
            OS_SPrintf(tmp, data_0210fdd8, c->postLen);
            ghiAppendHeaderToBuffer(b, data_0210fddc, tmp);
            ghiAppendHeaderToBuffer(b, data_0210fdec, ghiPostGetContentType(c));
        }
        if (c->extraHdr != NULL) {
            ghiAppendDataToBuffer(b, c->extraHdr, 0);
        }
        ghiAppendDataToBuffer(b, data_0210fd98, 2);
        if (c->useSend2 != 0) {
            if (!ghiEncryptDataToBuffer(&c->send, b->data, b->len)) {
                c->failed = 1;
                c->err = 0x11;
                return;
            }
            ghiResetBuffer(b);
        }
    }
    if (ghiSendBufferedData(c) && c->send.pos >= c->send.len) {
        ghiResetBuffer(&c->send);
        if (c->post != NULL && c->rawPost == 0) {
            c->state = 6;
        } else {
            c->state = 7;
        }
        ghiCallProgressCallback(c, 0, 0);
    }
}

#pragma thumb reset
