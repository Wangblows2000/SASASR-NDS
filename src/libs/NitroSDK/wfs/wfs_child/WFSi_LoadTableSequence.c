#include <nitro/types.h>

typedef struct {
    u32 w[16];
} UnkBlk_020dd674;

typedef struct {
    u32 a;
    u32 b;
    UnkBlk_020dd674 c;
    UnkBlk_020dd674 d;
} UnkPayload_020dd674;

typedef struct UnkNode_020dd674 {
    struct UnkNode_020dd674 *next;
    u32 cmd;
    u8 _8[0x10];
    UnkPayload_020dd674 pl;    /* 0x18 */
} UnkNode_020dd674;

typedef struct {
    u32 _0;
    UnkNode_020dd674 *free;    /* 0x04 */
} UnkQueue_020dd674;

typedef struct {
    u32 _0;
    u32 size;
} UnkInfo_020dd674;

typedef struct {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
} UnkAlloc_020dd674;

typedef struct UnkObj_020dd674 {
    u32 _0;
    void (*cb)(struct UnkObj_020dd674 *o, u32 a, u32 b);  /* 0x04 */
    UnkAlloc_020dd674 *allocator;                        /* 0x08 */
    u32 flags;                                           /* 0x0c */
    UnkQueue_020dd674 q;                                 /* 0x10 */
    u8 _18[0x6e8 - 0x18];
    UnkBlk_020dd674 blkA;                                /* 0x6e8 */
    UnkBlk_020dd674 blkB;                                /* 0x728 */
    UnkInfo_020dd674 *info[16];                          /* 0x768 */
    u8 _7a8[0xa30 - 0x7a8];
    u32 _a30;
    void *buf;                                           /* 0xa34 */
    u32 bufSize;                                         /* 0xa38 */
} UnkObj_020dd674;

typedef struct {
    u8 _0[0xe];
    s16 err;
} UnkMsg_020dd674;

typedef struct {
    u8 _0[4];
    u32 cmd;
} UnkMsgHdr_020dd674;

void WBT_PostCommand(UnkQueue_020dd674 *q, UnkNode_020dd674 *n, u32 x, void (*cb)(UnkObj_020dd674 *, UnkMsgHdr_020dd674 *));
void OS_Terminate(void);
void WFSi_ReallocBitmap(UnkObj_020dd674 *o, u32 size);
void WFSi_ParseTable(void *p);

static inline UnkNode_020dd674 *AllocNode(UnkQueue_020dd674 *q) {
    UnkNode_020dd674 *n = q->free;
    if (n != NULL) {
        q->free = n->next;
        n->next = NULL;
    }
    return n;
}

#pragma thumb on
void WFSi_LoadTableSequence(UnkObj_020dd674 *o, UnkMsgHdr_020dd674 *m) {
    UnkQueue_020dd674 *q = &o->q;
    UnkNode_020dd674 *n;

    if (m != NULL && ((UnkMsg_020dd674 *)m)->err != 0) {
        return;
    }
    if (m == NULL) {
        n = AllocNode(q);
        if (n == NULL) {
            return;
        }
        n->cmd = 2;
        WBT_PostCommand(q, n, 1, WFSi_LoadTableSequence);
    } else if (m->cmd == 3) {
        n = AllocNode(q);
        if (n != NULL) {
            UnkPayload_020dd674 *p = &n->pl;
            s32 i;
            p->a = 0;
            p->b = 0x28;
            for (i = 0; i < 16; i++) {
                p->d.w[i] = (u32)((u8 *)q + 0x310 + i * 0x28);
                p->c.w[i] = (u32)o->info[i];
            }
            n->cmd = 6;
            WBT_PostCommand(q, n, 1, WFSi_LoadTableSequence);
        }
    } else if (m->cmd == 7) {
        u32 size = o->info[0]->size;
        o->bufSize = size;
        o->buf = o->allocator->alloc(o->allocator->ctx, size, 1);
        if (o->buf == NULL) {
            OS_Terminate();
        }
        WFSi_ReallocBitmap(o, size);
        *(void **)&o->blkA = o->buf;
        size = o->bufSize;
        n = AllocNode(q);
        if (n != NULL) {
            UnkPayload_020dd674 *p = &n->pl;
            p->a = 0x20000;
            p->b = size;
            p->c = o->blkA;
            p->d = o->blkB;
            n->cmd = 4;
            WBT_PostCommand(q, n, 1, WFSi_LoadTableSequence);
        }
    } else if (m->cmd == 5) {
        WFSi_ParseTable(&o->_a30);
        o->flags = (o->flags & ~1) | 1;
        if (o->cb != NULL) {
            o->cb(o, 1, 0);
        }
    }
}
#pragma thumb reset
