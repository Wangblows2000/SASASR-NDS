#include <nitro/types.h>
#include "w96/hreq.h"

#pragma thumb on

extern const char data_0210fd50[];
extern const char data_0210fd64[];
extern const char data_0210fd6c[];
extern const char data_0210fd74[];
extern s32 data_0212100c;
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

char *func_020a0f34(W96HReq *c);

void func_020a23a4(W96HReq *c) {
    char tmp[16];
    W96Buf *b;
    const char *m;

    func_0209c578(8, 3, 16, data_0210fd50);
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
        func_0209ebc0(b, m, 0);
        if (c->proxy != NULL || data_0212100c != 0) {
            func_0209ebc0(b, c->url, 0);
        } else {
            func_0209ebc0(b, c->path, 0);
        }
        func_0209ebc0(b, data_0210fd7c, 0);
        if (c->port == 80) {
            func_0209ed60(b, data_0210fd88, c->host);
        } else {
            func_0209ebc0(b, data_0210fd90, 0);
            func_0209ebc0(b, c->host, 0);
            func_0209edb8(b, ':');
            func_0209ee28(b, c->port);
            func_0209ebc0(b, data_0210fd98, 2);
        }
        if (c->extraHdr == NULL || func_020e3a28(c->extraHdr, data_0210fd9c) == NULL) {
            func_0209ed60(b, data_0210fd9c, data_0210fda8);
        }
        if (c->keepAlive != 0) {
            func_0209ed60(b, data_0210fdb8, data_0210fdc4);
        } else {
            func_0209ed60(b, data_0210fdb8, data_0210fdd0);
        }
        if (c->post != NULL && c->rawPost == 0) {
            func_020d680c(tmp, data_0210fdd8, c->postLen);
            func_0209ed60(b, data_0210fddc, tmp);
            func_0209ed60(b, data_0210fdec, func_020a0f34(c));
        }
        if (c->extraHdr != NULL) {
            func_0209ebc0(b, c->extraHdr, 0);
        }
        func_0209ebc0(b, data_0210fd98, 2);
        if (c->useSend2 != 0) {
            if (!func_0209ec58(&c->send, b->data, b->len)) {
                c->failed = 1;
                c->err = 0x11;
                return;
            }
            func_0209ee4c(b);
        }
    }
    if (func_0209ee60(c) && c->send.pos >= c->send.len) {
        func_0209ee4c(&c->send);
        if (c->post != NULL && c->rawPost == 0) {
            c->state = 6;
        } else {
            c->state = 7;
        }
        func_0209ef70(c, 0, 0);
    }
}

#pragma thumb reset
