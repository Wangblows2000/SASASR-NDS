#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf8];
    int ff8;
    u16 ffc;
} W68SockCtx4;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0xa0 - 9];
    W68SockCtx4 *ctx;
    u8 pada4[8];
    s16 flags;
    s8 block;
    s8 type;
} W68Sock4;

typedef struct {
    u32 f0;
    W68Sock4 *s;
    u8 pad8[8];
    void *buf;
    u32 len;
    u16 *port;
    u32 *addr;
} W68RecvMsg;

void *CPS_SocRead(int *n);
void OS_Sleep(int ms);
void MI_CpuCopy(const void *src, void *dst, u32 n);
void CPS_SocConsume(u32 n);
int SOCLi_CopyCPSBuffer(W68Sock4 *s, void *buf, u32 len, u16 *port, u32 *addr);
void SOCLi_ConsumeCPSBuffer(W68Sock4 *s);

static inline BOOL W68_IsStream(W68Sock4 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCLi_ReadCallBack(W68RecvMsg *m) {
    W68Sock4 *s = m->s;
    u32 len = m->len;
    W68SockCtx4 *ctx = s->ctx;
    void *buf = m->buf;
    u16 *port = m->port;
    u32 *addr = m->addr;
    int start = *(volatile int *)&ctx->ff8;
    int n;
    void *p;
    int r;
    for (;;) {
        p = CPS_SocRead(&n);
        if (p == 0) {
            break;
        }
        if (n - start > 0) {
            break;
        }
        if (W68_IsStream(s) && s->f8 != 4) {
            p = 0;
            break;
        }
        OS_Sleep(10);
    }
    if (s->flags & 0x80) {
        return -15;
    }
    if (s->type == 4) {
        if (p == 0) {
            return 0;
        }
        if (len > n) {
            len = n;
        }
        MI_CpuCopy(p, buf, len);
        CPS_SocConsume(len);
        return len;
    }
    if (p != 0) {
        r = SOCLi_CopyCPSBuffer(s, buf, len, port, addr);
    } else {
        r = 0;
    }
    if (r <= 0) {
        return r;
    }
    if (ctx->ff8 >= ctx->ffc) {
        SOCLi_ConsumeCPSBuffer(s);
    }
    return r;
}

#pragma thumb reset
