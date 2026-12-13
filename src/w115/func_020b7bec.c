#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xe0];
    u8 mutex[0x18];
} W68SockCtx7;

typedef struct {
    u8 pad0[0xa4];
    W68SockCtx7 *ctx;
    u8 pada8[4];
    volatile s16 flags;
    s8 block;
    s8 type;
} W68Sock7;

int func_020b899c(W68Sock7 *s);
BOOL func_020d7340(void *m);
void func_020d72bc(void *m);
void func_020d72f8(void *m);
int func_020b7cb0(W68Sock7 *s, const void *buf, int len, u16 port, int a4, int blk);

static inline BOOL W68_IsOpen(W68Sock7 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(W68Sock7 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int func_020b7bec(W68Sock7 *s, const void *buf, int len, u16 port, int a4, int flags) {
    W68SockCtx7 *ctx;
    int blk;
    int r;
    if (func_020b899c(s)) {
        return -28;
    }
    if (!W68_IsOpen(s)) {
        return -39;
    }
    if (W68_IsStream(s)) {
        if (!(s->flags & 4) || (s->flags & 8)) {
            return -56;
        }
    }
    ctx = s->ctx;
    if ((flags & 4) || s->block == 0) {
        if (!func_020d7340(ctx->mutex)) {
            return -6;
        }
        blk = 0;
    } else {
        func_020d72bc(ctx->mutex);
        blk = 1;
    }
    r = func_020b7cb0(s, buf, len, port, a4, blk);
    func_020d72f8(ctx->mutex);
    return r;
}

#pragma thumb reset
