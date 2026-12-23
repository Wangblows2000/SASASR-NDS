#include <nitro/types.h>
#include "w104/blk.h"

typedef struct UnkBlk_020dd7e0 {
    u32 w[16];
} UnkBlk_020dd7e0;

typedef struct UnkQ_020dd7e0 {
    u8 pad000[4];
    UnkNode_020dd104 *freeList; /* 0x004 */
    u8 pad008[0x2ec - 0x8];
    u32 f2ec;                   /* 0x2ec */
    s16 f2f0;                   /* 0x2f0 */
    s16 f2f2;                   /* 0x2f2 */
} UnkQ_020dd7e0;

typedef struct UnkStruct_020dd7e0 {
    u8 pad000[0x10];
    UnkQ_020dd7e0 q;            /* 0x010 */
    u8 pad304[0x6e8 - 0x304];
    UnkBlk_020dd7e0 blk6e8;     /* 0x6e8 */
    UnkBlk_020dd7e0 blk728;     /* 0x728 */
    u8 pad768[0xa30 - 0x768];
    u32 fa30;                   /* 0xa30 */
    u8 pada34[0xa5c - 0xa34];
    u32 fa5c;                   /* 0xa5c */
    u32 fa60;                   /* 0xa60 */
    u32 fa64;                   /* 0xa64 */
    u32 fa68;                   /* 0xa68 */
    void (*cb)(struct UnkStruct_020dd7e0 *, u32, u32); /* 0xa6c */
    u32 fa70;                   /* 0xa70 */
} UnkStruct_020dd7e0;

typedef struct UnkRx_020dd7e0 {
    struct UnkRx_020dd7e0 *next; /* 0x00 */
    u32 kind;                    /* 0x04 */
    u8 pad08[6];
    s16 f0e;                     /* 0x0e */
    u8 pad10[4];
    UnkHdr_020dd104 h;           /* 0x14 */
} UnkRx_020dd7e0;

typedef struct UnkTx_020dd7e0 {
    u32 a;
    u32 b;
    UnkBlk_020dd7e0 blk1;
    UnkBlk_020dd7e0 blk2;
} UnkTx_020dd7e0;

void WFSi_ReallocBitmap(UnkStruct_020dd7e0 *p, u32 m);
void WFSi_ReadSequence(UnkStruct_020dd7e0 *p, UnkRx_020dd7e0 *n);

#pragma thumb on

static inline UnkNode_020dd104 *PopFree(UnkQ_020dd7e0 *q) {
    UnkNode_020dd104 *n = q->freeList;
    if (n != NULL) {
        q->freeList = n->next;
        n->next = NULL;
    }
    return n;
}

static inline void Enqueue(UnkQ_020dd7e0 *q, UnkNode_020dd104 *n, u32 kind, int mask) {
    n->kind = kind;
    WBT_PostCommand(q, n, mask, WFSi_ReadSequence);
}

static inline void SendCmd(UnkQ_020dd7e0 *q, u32 type, u32 val, u32 flag) {
    UnkHdr_020dd104 h;
    UnkNode_020dd104 *n;
    int len = (q->f2ec == 0 ? q->f2f2 : q->f2f0) + 14;
    h.type = type;
    h.val = val;
    h.flag = flag;
    h.hi = (u8)(len >> 8);
    h.lo = len;
    n = PopFree(q);
    if (n != NULL) {
        u8 *d = n->data;
        d[9] = 9;
        MI_CpuCopy8(&h, d, 9);
        Enqueue(q, n, 10, 1);
    }
}

void WFSi_ReadSequence(UnkStruct_020dd7e0 *p, UnkRx_020dd7e0 *n) {
    UnkQ_020dd7e0 *q = &p->q;
    UnkHdr_020dd104 *h;
    u32 kind;

    if (n != NULL && n->f0e != 0) {
        return;
    }
    if (n == NULL) {
        SendCmd(q, 0, p->fa60 + p->fa30, p->fa64);
        return;
    }
    kind = n->kind;
    if (kind == 11) {
        return;
    }
    h = &n->h;
    if (kind == 10 && h->type == 1) {
        if (h->flag == 0) {
            UnkNode_020dd104 *t = PopFree(q);
            if (t == NULL) {
                return;
            }
            Enqueue(q, t, 2, 1);
        } else {
            u32 val = h->val;
            u32 b;
            UnkNode_020dd104 *t;
            p->fa5c = val;
            p->blk6e8.w[0] = p->fa68;
            b = p->fa64;
            t = PopFree(q);
            if (t == NULL) {
                return;
            }
            {
                UnkTx_020dd7e0 *x = (UnkTx_020dd7e0 *)&t->data;
                x->a = val;
                x->b = b;
                x->blk1 = p->blk6e8;
                x->blk2 = p->blk728;
                Enqueue(q, t, 4, 1);
            }
        }
    } else if (kind == 3) {
        WFSi_ReallocBitmap(p, ~0u);
        WFSi_ReadSequence(p, NULL);
    } else if (kind == 5) {
        SendCmd(q, 2, p->fa5c, 1);
    } else if (kind == 10 && h->type == 3) {
        void (*cb)(UnkStruct_020dd7e0 *, u32, u32);
        u32 arg;
        p->fa68 = 0;
        cb = p->cb;
        arg = p->fa70;
        p->cb = NULL;
        p->fa70 = 0;
        if (cb != NULL) {
            cb(p, 1, arg);
        }
    }
}

#pragma thumb reset
