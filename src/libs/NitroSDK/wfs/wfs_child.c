#include <nitro/types.h>
#include "libs/NitroSDK/wfs/wfs_child.h"
#include "libs/NitroSDK/math/clz.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wbt/wbt_context.h"
#include "libs/NitroSDK/wfs/types.h"
#include "libs/NitroSDK/wfs/wfs_format.h"

typedef struct UnkMsg_020dd674 UnkMsg_020dd674;
typedef struct UnkTx_020dd7e0 UnkTx_020dd7e0;

struct UnkMsg_020dd674 {
    u8 _0[0xe];
    s16 err;
};

struct UnkTx_020dd7e0 {
    u32 a;
    u32 b;
    UnkBlk_020dd7e0 blk1;
    UnkBlk_020dd7e0 blk2;
};

#pragma thumb on

void WFSi_ReallocBitmap(UnkStruct_020dd5f4 *p, s32 n) {
    if (n < 0) {
        n = p->size;
        p->size = 0;
    }
    if (p->size < (u32)n) {
        int len = p->f2fc == 0 ? p->f302 : p->f300;
        UnkAlloc_020dd5f4 *a;
        void *b;
        p->size = n;
        p->allocator->free(p->allocator->ctx, p->buf);
        len -= 14;
        a = p->allocator;
        b = a->alloc(a->ctx, (((u32)(n + len - 1) / len + 0x1f) & ~3) << 2, 4);
        p->buf = b;
        if (b == NULL) {
            OS_Terminate();
        }
        p->f728 = p->buf;
    }
}

#pragma thumb reset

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
        ((void (*)(UnkQueue_020dd674 *, UnkNode_020dd674 *, u32, void (*)(UnkObj_020dd674 *, UnkMsgHdr_020dd674 *)))WBT_PostCommand)(q, n, 1, WFSi_LoadTableSequence);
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
            ((void (*)(UnkQueue_020dd674 *, UnkNode_020dd674 *, u32, void (*)(UnkObj_020dd674 *, UnkMsgHdr_020dd674 *)))WBT_PostCommand)(q, n, 1, WFSi_LoadTableSequence);
        }
    } else if (m->cmd == 7) {
        u32 size = o->info[0]->size;
        o->bufSize = size;
        o->buf = o->allocator->alloc(o->allocator->ctx, size, 1);
        if (o->buf == NULL) {
            OS_Terminate();
        }
        WFSi_ReallocBitmap((UnkStruct_020dd5f4 *)o, size);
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
            ((void (*)(UnkQueue_020dd674 *, UnkNode_020dd674 *, u32, void (*)(UnkObj_020dd674 *, UnkMsgHdr_020dd674 *)))WBT_PostCommand)(q, n, 1, WFSi_LoadTableSequence);
        }
    } else if (m->cmd == 5) {
        WFSi_ParseTable((WFSTable *)&o->_a30);
        o->flags = (o->flags & ~1) | 1;
        if (o->cb != NULL) {
            o->cb(o, 1, 0);
        }
    }
}
#pragma thumb reset

/* 9-byte command header (copied into node->data) */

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
    ((void (*)(void *, void *, u16, void *))WBT_PostCommand)(q, n, mask, WFSi_ReadSequence);
}

static inline void SendCmd(UnkQ_020dd7e0 *q, u32 type, u32 val, u32 flag) {
    WFSMessage h;
    UnkNode_020dd104 *n;
    int len = (q->f2ec == 0 ? q->f2f2 : q->f2f0) + 14;
    h.type = type;
    h.arg = val;
    h.value = flag;
    h.packetLengthHigh = (u8)(len >> 8);
    h.packetLengthLow = len;
    n = PopFree(q);
    if (n != NULL) {
        u8 *d = n->data;
        d[9] = 9;
        MI_CpuCopy8(&h, d, 9);
        Enqueue(q, n, 10, 1);
    }
}

void WFSi_ReadSequence(UnkStruct_020dd7e0 *p, WMSetMPParameterReq *n) {
    UnkQ_020dd7e0 *q = &p->q;
    WFSMessage *h;
    u32 kind;

    if (n != NULL && (s16)n->param.defaultRetryCount != 0) {
        return;
    }
    if (n == NULL) {
        SendCmd(q, 0, p->fa60 + p->fa30, p->fa64);
        return;
    }
    kind = n->param.mask;
    if (kind == 11) {
        return;
    }
    h = (WFSMessage *)&n->param.unk_10;
    if (kind == 10 && h->type == 1) {
        if (h->value == 0) {
            UnkNode_020dd104 *t = PopFree(q);
            if (t == NULL) {
                return;
            }
            Enqueue(q, t, 2, 1);
        } else {
            u32 val = h->arg;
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
        WFSi_ReallocBitmap((UnkStruct_020dd5f4 *)p, ~0u);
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

void WFSi_ChildEventCallback(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)p1 + 0x4) == 0xa) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0xa68);
        if (t0 != 0) {
            ((s32 (*)())WFSi_ReadSequence)(p0, p1, t0);
        }
    }
}

void WFS_CallChildConnectHook(void) {
}

void WFS_CallChildDisconnectHook(void) {
}

void WFS_CallChildPacketSendHook(s32 p0, u8 *p1) {
    s32 t0 = WBT_CallPacketSendHook((WBTContext *)((u8 *)p0 + 0x10), (u8 *)(*(u32 *)p1), *(u32 *)((u8 *)p1 + 0x4), 0);
    *(u32 *)((u8 *)p1 + 0x4) = t0;
}

void WFS_CallChildPacketRecvHook(u8 *p, WFSPacketArg *a) {
    u32 m = a->aidBitmap;
    u32 n = 32 - MATH_CountLeadingZerosFunc(~m & (m - 1));
    WBT_CallPacketRecvHook((UnkCtx_020dc4f4 *)(p + 0x10), n, a->buffer, a->length);
}

void WFS_InitChildContext(UnkStruct_020dda5c *p, u32 a, u32 b, u32 c) {
    UnkNode_020dda5c *n;
    int i;
    p->f000 = a;
    p->flags &= ~1;
    p->f004 = b;
    p->f008 = c;
    for (i = 0; i < 16; i++) {
        p->ptr[i] = &p->ent[i];
        p->a[i] = 0;
        p->b[i] = 0;
    }
    p->fa28 = 0;
    p->fa2c = 0;
    p->fa5c = 0;
    p->fa68 = 0;
    p->fa38 = 0;
    p->fa34 = 0;
    p->fa74 = 0;
    ((void (*)(void *, void *, void *))WBT_InitContext)(p->q, p, WFSi_ChildEventCallback);
    i = 2;
    n = p->nodes;
    while (--i >= 0) {
        n->next = p->freeList;
        p->freeList = n;
        n++;
    }
}

void WFS_EndChildContext(WFSChildContext *p) {
    p->allocator->free(p->allocator->userData, p->bitmapBuffer);
    WBT_ResetContext((WBTContext *)((u8 *)&p->wbt), 0);
    if (p->table.buffer != NULL) {
        p->allocator->free(p->allocator->userData, p->table.buffer);
        p->table.buffer = NULL;
    }
    if (p->readCallback != NULL) {
        p->readCallback(p->readArg, 0, p->readArg);
    }
    if (p->endHook != NULL) {
        p->endHook(p);
    }
}

void WFSi_StartChildContext(UnkStruct_020ddb4c *p, const u32 *a) {
    u32 v = *a;
    p->f302 = 0;
    p->f300 = 0;
    p->f2fc = v;
    WFSi_LoadTableSequence((UnkObj_020dd674 *)p, 0);
}

void WFSi_ReadRomAsync(UnkStruct_020ddb68 *p, u32 a, u32 b, u32 c, u32 d, u32 e) {
    if (p->active) {
        p->fa68 = a;
        p->fa60 = b;
        p->fa64 = c;
        p->fa6c = d;
        p->fa70 = e;
        WFSi_ReallocBitmap((UnkStruct_020dd5f4 *)p, c);
        WFSi_ReadSequence((UnkStruct_020dd7e0 *)p, 0);
    }
}

#pragma thumb reset

