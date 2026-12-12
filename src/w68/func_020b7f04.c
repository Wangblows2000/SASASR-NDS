#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x102];
    u16 used;
    u8 queue[8];
} W68SockCtx9;

typedef struct {
    u8 pad0[0x54];
    int f54;
    u8 *f58;
    u8 pad5c[0xa4 - 0x5c];
    W68SockCtx9 *ctx;
    u8 pada8[4];
    volatile s16 flags;
    s8 block;
    s8 type;
} W68Sock9;

typedef struct {
    u32 f0;
    W68Sock9 *s;
    u8 pad8[0x20 - 8];
    u16 f20;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    u32 f28;
} W68SendMsg9;

void func_020bb42c(u16 a, u16 b, u32 c);
int func_020b7ff8(int n);
int func_020b8058(u8 *p, int n, W68SendMsg9 *m);
int func_020bba84(u8 *p, int n);
void func_020bb5e0(void);
void func_020d6d60(void *q);

static inline BOOL W68_IsStream(W68Sock9 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int func_020b7f04(W68SendMsg9 *m) {
    W68Sock9 *s = m->s;
    W68SockCtx9 *ctx = s->ctx;
    int mss;
    int total = 0;
    u8 *buf;
    int hdr;
    int r;
    if (s->type == 2 && (s->flags & 8)) {
        return -28;
    }
    if ((s->type != 0 && s->type != 4) || (s->flags & 4)) {
    if (m->f28 != 0) {
        func_020bb42c(m->f24, m->f26, m->f28);
    }
    hdr = W68_IsStream(s) ? 0x36 : 0x2a;
    buf = s->f58;
    if (s->type == 0 || s->type == 4) {
        mss = func_020b7ff8(s->f54 - hdr);
    } else {
        mss = s->f54 - hdr;
    }
    for (;;) {
        int n = func_020b8058(buf + hdr, mss, m);
        if (n <= 0) {
            break;
        }
        r = func_020bba84(buf + hdr, n);
        if (r <= 0) {
            if (W68_IsStream(s)) {
                s->flags &= ~0xe;
                s->flags |= 0x80;
                func_020bb5e0();
            }
            total = -76;
            break;
        }
        total += r;
    }
    } else {
        total = -76;
    }
    ctx->used = m->f20;
    func_020d6d60(ctx->queue);
    return total;
}

#pragma thumb reset
