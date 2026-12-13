#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x800];
    u32 f800;
    u8 pad804[0xc];
    void *cb;
    u8 pad814[0x1c];
} UnkSsl_020723d4;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020723d4 *ssl;
    u8 pad10[0x90];
    UnkSsl_020723d4 sslBody;
} UnkSub_020723d4;

typedef struct {
    char *start;
    char *cur;
    char *end;
    u32 size;
} UnkBuf_020723d4;

typedef struct {
    u8 pad0[0x101c];
    s32 timeout;
    s32 state;
    u8 pad1024[0x100];
    u32 f1124;
    u32 f1128;
    s32 sock;
    s32 useSsl;
    u16 port;
    u16 pad1136;
    UnkSub_020723d4 sub;
    u8 pad1a08[0x2c];
    char *req;
    u8 pad1a38[0xc];
    UnkBuf_020723d4 buf;
    u8 mutex[0x18];
    s32 total;
    s32 recvd;
} UnkCtx_020723d4;

extern char data_0210c348[];
extern s32 data_02121e28;

void func_020722cc(UnkCtx_020723d4 *p);
s32 func_02072318(UnkCtx_020723d4 *p);
BOOL func_02072278(UnkCtx_020723d4 *p);
BOOL func_02072328(UnkCtx_020723d4 *p);
void func_020728b4(void);
void func_020bb46c(void);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020bcad4(const char *s, s32 n);
void func_020bebf0(s32 n);
void func_020bb42c(s32 a, u16 port, s32 sock);
s32 func_020bb54c(void);
void func_020bb4a0(void);
void func_020bb400(void);
u32 func_020e378c(const char *s);
s32 func_020bba84(const char *s, u32 n);
void func_020bbb2c(void);
u64 func_020d7dd8(void);
s32 func_020bbadc(void);
void *func_020bb6cc(s32 *n);
void func_020d72bc(void *m);
void func_020d72f8(void *m);
void func_020bb7d8(s32 n);
void func_020bb5b8(void);
void func_020bb5e0(void);
u64 _ll_udiv(u64 a, u64 b);


void func_020723d4(UnkCtx_020723d4 *p) {
    s32 n;
    UnkSub_020723d4 *sub;
    UnkSsl_020723d4 *ssl;
    UnkBuf_020723d4 *buf;
    s32 sock;
    s32 len;
    s32 max;
    char *cur;
    void *data;
    u64 t0;
    BOOL ready = 0;
    u64 lim;
    s32 timeout;
    char *req;

    sub = &p->sub;
    buf = &p->buf;
    ssl = &p->sub.sslBody;
    timeout = p->timeout;
    if (timeout <= 0) {
        timeout = 60000;
    }
    func_020722cc(p);
    sock = func_02072318(p);
    if (sock == 0) {
        p->state = 2;
        return;
    }
    p->sock = sock;
    func_020bb46c();
    if (p->useSsl == 1) {
        func_020d5174(ssl, 0, sizeof(UnkSsl_020723d4));
        ssl->cb = func_020728b4;
        ssl->f800 = p->f1124;
        sub->ssl = ssl;
        func_020bcad4(data_0210c348, 0xc);
        func_020bebf0(1);
    }
    func_020bb42c(0, p->port, sock);
    if (func_020bb54c()) {
        p->state = 3;
        func_020bb4a0();
        func_020bb400();
        return;
    }
    req = p->req;
    n = func_020bba84(req, func_020e378c(req));
    if (n <= 0) {
        p->state = 5;
        goto fail;
    }
    func_020bbb2c();
    if (!func_02072278(p)) {
        p->state = 7;
        goto fail;
    }
    buf->cur = buf->start;
    buf->end = buf->start + buf->size;
    t0 = func_020d7dd8();
    lim = timeout;
    for (;;) {
        if (data_02121e28 == 0) {
            p->state = 5;
            goto fail;
        }
        n = func_020bbadc();
        if (n < 0) {
            break;
        }
        if (n > 0) {
            t0 = func_020d7dd8();
            data = func_020bb6cc(&n);
            if (data == 0) {
                break;
            }
            len = n;
            max = buf->end - 1 - buf->cur;
            if (len >= max) {
                len = max;
            }
            func_020d5208(data, buf->cur, len);
            cur = buf->cur;
            buf->cur = cur + len;
            cur[len] = 0;
            if (ready == 1) {
                func_020d72bc(p->mutex);
                p->recvd += len;
                func_020d72f8(p->mutex);
            } else {
                ready = func_02072328(p);
            }
            if ((u32)n > (u32)len) {
                func_020bb7d8(n);
                break;
            }
            func_020bb7d8(len);
        }
        if (p->total >= 0 && p->recvd >= p->total) {
            break;
        }
        if (lim < _ll_udiv((func_020d7dd8() - t0) << 6, 0x82ea)) {
            p->state = 6;
            goto fail;
        }
        if (!func_02072278(p)) {
            p->state = 7;
            goto fail;
        }
    }
    func_020bb5b8();
    func_020bb5e0();
    func_020bb4a0();
    func_020bb400();
    p->state = 8;
    return;
fail:
    func_020bb5b8();
    func_020bb5e0();
    func_020bb4a0();
    func_020bb400();
}

#pragma thumb reset
