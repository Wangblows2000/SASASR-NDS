#include <nitro/types.h>

#pragma thumb on

typedef struct W68Pkt W68Pkt;
struct W68Pkt {
    W68Pkt *next;
};

typedef struct {
    u8 pad0[0x100];
    W68Pkt *tail;
    W68Pkt *head;
    u16 used;
    u8 pad10a[2];
    u8 queue[8];
} W68SockCtx11;

typedef struct {
    u8 pad0[0xa0];
    W68SockCtx11 *rctx;
    void *sctx;
    u8 pada8[4];
    s16 flags;
    s8 block;
    s8 type;
} W68Sock11;

typedef struct {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
} W68Alloc;

extern W68Alloc *data_021136cc;

int func_020d83fc(void);
void func_020d8410(int en);
void func_020b8398(void *ctx);
void func_020d6d60(void *q);
void func_020b8924(W68Sock11 *s);
void func_020b898c(W68Sock11 *s);

static inline BOOL W68_IsStream(W68Sock11 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

void func_020b82d4(W68Sock11 *s) {
    int en;
    W68Pkt *pkt;
    W68Pkt *next;
    if (s == 0) {
        return;
    }
    s->flags = 0;
    if (W68_IsStream(s)) {
        func_020b8398(s->sctx);
        func_020b8398(s->rctx);
    } else if (s->type == 1) {
        pkt = s->rctx->head;
        while (pkt != 0) {
            next = pkt->next;
            data_021136cc->free(pkt);
            pkt = next;
        }
        s->rctx->used = 0;
        s->rctx->tail = 0;
        s->rctx->head = 0;
        func_020d6d60(s->rctx->queue);
        func_020b8398(s->rctx);
    } else if (s->type == 2) {
        func_020b8398(s->sctx);
    }
    en = func_020d83fc();
    func_020b8924(s);
    func_020b898c(s);
    data_021136cc->free(s);
    func_020d8410(en);
}

#pragma thumb reset
