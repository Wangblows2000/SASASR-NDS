#include <nitro/types.h>

#pragma thumb on

typedef struct W68Pkt W68Pkt;
struct W68Pkt {
    W68Pkt *next;
    u16 len;
    u16 port;
    u32 addr;
    u8 data[4];
};

typedef struct {
    u8 pad0[0xfe];
    s8 ffe;
    u8 padff;
    W68Pkt *tail;
    W68Pkt *head;
    u16 used;
    u8 pad10a[2];
    u8 queue[8];
} W68SockCtx5;

typedef struct {
    u8 pad0[0xa0];
    W68SockCtx5 *ctx;
    u8 pada4[8];
    volatile s16 flags;
} W68Sock5;

typedef struct {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
} W68Alloc;

extern W68Alloc *SOCLiConfigPtr;

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int en);
void OS_SleepThread(void *q);
int SOCL_SocketIsInvalid(W68Sock5 *s);
void MI_CpuCopy(const void *src, void *dst, u32 n);

static inline BOOL W68_IsOpen(W68Sock5 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

int SOCLi_ReadUdpBuffer(W68Sock5 *s, void *buf, int len, u16 *port, u32 *addr, int flags) {
    W68SockCtx5 *ctx = s->ctx;
    int en = OS_DisableInterrupts();
    W68Pkt *pkt = ctx->head;
    int ret;
    if (pkt == 0) {
        int blk = flags & 1;
        do {
            if (!blk) {
                ret = -6;
                break;
            }
            OS_SleepThread(ctx->queue);
            if (SOCL_SocketIsInvalid(s) || !W68_IsOpen(s)) {
                ret = -56;
                break;
            }
            pkt = ctx->head;
        } while (pkt == 0);
    }
    if (pkt != 0) {
        if (len > pkt->len) {
            len = pkt->len;
        }
        MI_CpuCopy(pkt->data, buf, len);
        if (port != 0) {
            *port = pkt->port;
        }
        if (addr != 0) {
            *addr = pkt->addr;
        }
        ret = pkt->len;
        if (ctx->ffe == 0) {
            ctx->head = pkt->next;
            if (pkt->next == 0) {
                ctx->tail = 0;
            }
            SOCLiConfigPtr->free(pkt);
            ctx->used -= (u16)ret;
        }
    }
    OS_RestoreInterrupts(en);
    return ret;
}

#pragma thumb reset
