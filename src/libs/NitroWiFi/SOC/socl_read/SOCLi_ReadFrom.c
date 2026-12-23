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

int SOCL_SocketIsInvalid(W68Sock2 *s);
int OS_GetProcMode(void);
BOOL OS_TryLockMutex(void *m);
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
int SOCLi_ReadAndConsumeBuffer(W68Sock2 *s, void *buf, int len, int a3, int a4, int blk, int flags);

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

int SOCLi_ReadFrom(W68Sock2 *s, void *buf, int len, int a3, int a4, int flags) {
    int blk;
    W68SockCtx *ctx;
    int r;
    if (SOCL_SocketIsInvalid(s)) {
        return -28;
    }
    if ((flags & 4) || s->block == 0) {
        if (s->type == 4) {
            return -28;
        }
        blk = 0;
    } else {
        if (OS_GetProcMode() == 0x12) {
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
        if (!OS_TryLockMutex(ctx->mutex)) {
            return -6;
        }
    } else {
        OS_LockMutex(ctx->mutex);
    }
    r = SOCLi_ReadAndConsumeBuffer(s, buf, len, a3, a4, blk, flags);
    OS_UnlockMutex(ctx->mutex);
    return r;
}

#pragma thumb reset
