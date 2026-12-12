#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xe0];
    u8 mutex[0x18];
} W68SockCtx;

typedef struct {
    u8 pad0[0xa0];
    W68SockCtx *ctx;
    u8 pada4[8];
    volatile s16 flags;
    s8 block;
    s8 type;
} W68Sock2;

int func_020b899c(W68Sock2 *s);
int func_020d8460(void);
BOOL func_020d7340(void *m);
void func_020d72bc(void *m);
void func_020d72f8(void *m);
int func_020b76d4(W68Sock2 *s, void *buf, int len, int a3, int a4, int blk, int flags);

static inline BOOL W68_IsOpen(W68Sock2 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(W68Sock2 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int func_020b75e8(W68Sock2 *s, void *buf, int len, int a3, int a4, int flags) {
    int blk;
    W68SockCtx *ctx;
    int r;
    if (func_020b899c(s)) {
        return -28;
    }
    if ((flags & 4) || s->block == 0) {
        if (s->type == 4) {
            return -28;
        }
        blk = 0;
    } else {
        if (func_020d8460() == 0x12) {
            return -28;
        }
        blk = 1;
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
    if (!(blk & 1)) {
        if (!func_020d7340(ctx->mutex)) {
            return -6;
        }
    } else {
        func_020d72bc(ctx->mutex);
    }
    r = func_020b76d4(s, buf, len, a3, a4, blk, flags);
    func_020d72f8(ctx->mutex);
    return r;
}

#pragma thumb reset
