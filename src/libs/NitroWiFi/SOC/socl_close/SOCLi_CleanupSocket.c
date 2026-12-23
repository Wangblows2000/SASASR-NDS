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

extern W68Alloc *SOCLiConfigPtr;

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int en);
void SOCLi_FreeCommandPipe(void *ctx);
void OS_WakeupThread(void *q);
void SOCLi_SocketUnregister(W68Sock11 *s);
void SOCLi_SocketUnregisterTrash(W68Sock11 *s);

static inline BOOL W68_IsStream(W68Sock11 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

void SOCLi_CleanupSocket(W68Sock11 *s) {
    int en;
    W68Pkt *pkt;
    W68Pkt *next;
    if (s == 0) {
        return;
    }
    s->flags = 0;
    if (W68_IsStream(s)) {
        SOCLi_FreeCommandPipe(s->sctx);
        SOCLi_FreeCommandPipe(s->rctx);
    } else if (s->type == 1) {
        pkt = s->rctx->head;
        while (pkt != 0) {
            next = pkt->next;
            SOCLiConfigPtr->free(pkt);
            pkt = next;
        }
        s->rctx->used = 0;
        s->rctx->tail = 0;
        s->rctx->head = 0;
        OS_WakeupThread(s->rctx->queue);
        SOCLi_FreeCommandPipe(s->rctx);
    } else if (s->type == 2) {
        SOCLi_FreeCommandPipe(s->sctx);
    }
    en = OS_DisableInterrupts();
    SOCLi_SocketUnregister(s);
    SOCLi_SocketUnregisterTrash(s);
    SOCLiConfigPtr->free(s);
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
