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

int SOCL_SocketIsInvalid(W68Sock7 *s);
BOOL OS_TryLockMutex(void *m);
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
int SOCLi_WriteBuffer(W68Sock7 *s, const void *buf, int len, u16 port, int a4, int blk);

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

int SOCL_WriteTo(W68Sock7 *s, const void *buf, int len, u16 port, int a4, int flags) {
    W68SockCtx7 *ctx;
    int blk;
    int r;
    if (SOCL_SocketIsInvalid(s)) {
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
        if (!OS_TryLockMutex(ctx->mutex)) {
            return -6;
        }
        blk = 0;
    } else {
        OS_LockMutex(ctx->mutex);
        blk = 1;
    }
    r = SOCLi_WriteBuffer(s, buf, len, port, a4, blk);
    OS_UnlockMutex(ctx->mutex);
    return r;
}

#pragma thumb reset
