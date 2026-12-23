#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf8];
    u32 ff8;
    u8 padfc[2];
    s8 ffe;
} W68SockCtx3;

typedef struct {
    u8 pad0[0xa0];
    W68SockCtx3 *ctx;
    u8 pada4[8];
    s16 flags;
    s8 block;
    s8 type;
    u16 fb0;
} W68Sock3;

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int en);
void *SOCLi_ReadCPSBuffer(W68Sock3 *s, int *n, u16 *p1, u16 *p0, u32 *addr);
void MI_CpuCopy(const void *src, void *dst, u32 n);

static inline BOOL W68_IsStream(W68Sock3 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCLi_CopyCPSBuffer(W68Sock3 *s, void *buf, int len, u16 *port, u32 *addr) {
    int n;
    u32 a;
    u16 ports[2];
    int en = OS_DisableInterrupts();
    void *p;
    int r;
    W68SockCtx3 *ctx;
    p = SOCLi_ReadCPSBuffer(s, &n, &ports[1], &ports[0], &a);
    if (p != 0) {
        r = n;
        if (r == 0) {
            r = -6;
        } else {
            if (len > r) {
                len = r;
            }
            if (W68_IsStream(s)) {
                r = len;
            }
            MI_CpuCopy(p, buf, len);
            ctx = s->ctx;
            if (ctx->ffe == 0) {
                ctx->ff8 += r;
            }
        }
    } else {
        if (n == 0) {
            r = 0;
        } else {
            r = -28;
        }
        s->flags &= ~6;
    }
    if (r >= 0) {
        if (port != 0 && addr != 0) {
            *port = ports[0];
            *addr = a;
        }
        if (s->fb0 == 0) {
            s->fb0 = ports[1];
        }
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
