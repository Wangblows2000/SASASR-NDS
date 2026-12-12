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

extern W68Alloc *data_021136cc;
extern W68DropStat data_02121c34;

int func_020d83fc(void);
void func_020d8410(int en);
void func_020d6d60(void *q);
void func_020d5368(const void *src, void *dst, u32 n);

int func_020b7b18(const void *data, u32 len, W68Sock6 *s) {
    W68SockCtx6 *ctx = s->ctx;
    int en = func_020d83fc();
    W68Pkt *pkt;
    if (ctx->max >= ctx->used + len) {
        pkt = data_021136cc->alloc(len + 0xc);
        if (pkt != 0) {
            ctx->used += (u16)len;
            pkt->next = 0;
            pkt->len = len;
            pkt->port = s->port;
            pkt->addr = s->addr;
            func_020d5368(data, pkt->data, len);
            if (ctx->tail != 0) {
                (*(W68Pkt *volatile *)&ctx->tail)->next = pkt;
            }
            ctx->tail = pkt;
            if (ctx->head == 0) {
                ctx->head = pkt;
            }
        } else {
            data_02121c34.nomem++;
        }
    } else {
        data_02121c34.full++;
    }
    if (s->fb0 == 0) {
        s->fb0 = s->fa;
    }
    s->port = s->port2;
    s->addr = s->addr2;
    func_020d6d60(ctx->queue);
    func_020d8410(en);
    return 1;
}

#pragma thumb reset
