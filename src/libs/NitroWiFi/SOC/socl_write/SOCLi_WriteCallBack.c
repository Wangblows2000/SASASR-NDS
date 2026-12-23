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

void CPS_SocBind(u16 a, u16 b, u32 c);
int SOCLi_GetOptimumSendBufLen(int n);
int SOCLi_MemCpy(u8 *p, int n, W68SendMsg9 *m);
int CPS_SocWrite(u8 *p, int n);
void CPS_TcpClose(void);
void OS_WakeupThread(void *q);

static inline BOOL W68_IsStream(W68Sock9 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCLi_WriteCallBack(W68SendMsg9 *m) {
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
        CPS_SocBind(m->f24, m->f26, m->f28);
    }
    hdr = W68_IsStream(s) ? 0x36 : 0x2a;
    buf = s->f58;
    if (s->type == 0 || s->type == 4) {
        mss = SOCLi_GetOptimumSendBufLen(s->f54 - hdr);
    } else {
        mss = s->f54 - hdr;
    }
    for (;;) {
        int n = SOCLi_MemCpy(buf + hdr, mss, m);
        if (n <= 0) {
            break;
        }
        r = CPS_SocWrite(buf + hdr, n);
        if (r <= 0) {
            if (W68_IsStream(s)) {
                s->flags &= ~0xe;
                s->flags |= 0x80;
                CPS_TcpClose();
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
    OS_WakeupThread(ctx->queue);
    return total;
}

#pragma thumb reset
