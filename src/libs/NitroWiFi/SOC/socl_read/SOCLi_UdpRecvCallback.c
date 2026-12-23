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
    u8 pad0[0x100];
    W68Pkt *tail;
    W68Pkt *head;
    u16 used;
    u16 max;
    u8 queue[8];
} W68SockCtx6;

typedef struct {
    u8 pad0[0xa];
    u16 fa;
    u8 padc[0x18 - 0xc];
    u16 port;
    u16 port2;
    u32 addr;
    u32 addr2;
    u8 pad24[0xa0 - 0x24];
    W68SockCtx6 *ctx;
    u8 pada4[0xb0 - 0xa4];
    u16 fb0;
} W68Sock6;

typedef struct {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
} W68Alloc;

typedef struct {
    u32 nomem;
    u32 full;
} W68DropStat;

extern W68Alloc *SOCLiConfigPtr;
extern W68DropStat SOCLi_CheckCount;

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int en);
void OS_WakeupThread(void *q);
void MI_CpuCopy(const void *src, void *dst, u32 n);

int SOCLi_UdpRecvCallback(const void *data, u32 len, W68Sock6 *s) {
    W68SockCtx6 *ctx = s->ctx;
    int en = OS_DisableInterrupts();
    W68Pkt *pkt;
    if (ctx->max >= ctx->used + len) {
        pkt = SOCLiConfigPtr->alloc(len + 0xc);
        if (pkt != 0) {
            ctx->used += (u16)len;
            pkt->next = 0;
            pkt->len = len;
            pkt->port = s->port;
            pkt->addr = s->addr;
            MI_CpuCopy(data, pkt->data, len);
            if (ctx->tail != 0) {
                (*(W68Pkt *volatile *)&ctx->tail)->next = pkt;
            }
            ctx->tail = pkt;
            if (ctx->head == 0) {
                ctx->head = pkt;
            }
        } else {
            SOCLi_CheckCount.nomem++;
        }
    } else {
        SOCLi_CheckCount.full++;
    }
    if (s->fb0 == 0) {
        s->fb0 = s->fa;
    }
    s->port = s->port2;
    s->addr = s->addr2;
    OS_WakeupThread(ctx->queue);
    OS_RestoreInterrupts(en);
    return 1;
}

#pragma thumb reset
