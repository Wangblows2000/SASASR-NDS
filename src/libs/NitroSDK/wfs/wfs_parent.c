#include <nitro/types.h>
#include "libs/NitroSDK/wfs/wfs_parent.h"
#include "libs/NitroSDK/math/clz.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wbt/wbt_context.h"
#include "libs/NitroSDK/wfs/types.h"
#include "libs/NitroSDK/wfs/wfs_child.h"
#include "libs/NitroSDK/wfs/wfs_format.h"

typedef struct UnkData_020dce14 UnkData_020dce14;
typedef struct UnkReq_020dce14 UnkReq_020dce14;

struct UnkData_020dce14 {
    u32 type : 4;
    u32 pad : 28;
    u32 f4;
    u32 f8;
    s16 len;
};

struct UnkReq_020dce14 {
    u32 addr;
    u32 len;
    void *buf;
};

#pragma thumb on

void WFSi_ParentRequestRom(UnkStruct_020dcdf4 *s, u32 b) {
    if (s->obj != NULL) {
        s->method(s->obj, b);
    } else if (s->cb != NULL) {
        s->cb(s, 0, b);
    }
}

#pragma thumb reset

static inline u32 Ctz_020dce14(u32 v)
{
    return 32 - MATH_CountLeadingZerosFunc(~v & (v - 1));
}

static inline s32 Block_020dce14(UnkCtx_020dce14 *c)
{
    return c->sel == 0 ? c->b : c->a;
}

static inline WFSBlock *Slot_020dce14(UnkCtx_020dce14 *c, s32 i) { return &c->slot[i]; }
#pragma thumb on
void WFSi_ParentEventCallback(UnkCtx_020dce14 *c, UnkMsg_020dce14 *m)
{
    UnkReq_020dce14 r0;
    UnkReq_020dce14 r;
    u32 ie;
    u32 aid;
    WFSBlock *s;
    WFSMessage *p;
    WFSBlock *found;
    u32 old;
    u32 off;
    s32 i;

    {
        u32 bits = m->bits;
        aid = 32 - MATH_CountLeadingZerosFunc(~bits & (bits - 1));
    }
    switch (m->kind) {
    case 0xa:
        if (m->h8 == 0) {
            c->fe28 = 0;
        }
        break;
    case 0xc:
        switch (m->cmd) {
        case 2:
            break;
        case 8:
            break;
        case 0xa:
            p = &m->info;
            off = aid * sizeof(WFSMessage);
            *(WFSMessage *)((u8 *)c->peer + off) = *p;
            switch (p->type) {
            case 0: {
                u32 f4 = p->arg;
                u32 val = p->value;
                u32 id = (p->packetLengthHigh << 8) | p->packetLengthLow;
                if (c->err != 0 || id != Block_020dce14(c) + 0xe) {
                    c->err = 1;
                    c->errmask |= 1 << aid;
                } else {
                    found = NULL;
                    for (i = 0; (1 << i) <= c->used; i++) {
                        if ((1 << i) & c->used) {
                            if (c->slot[i].address == f4 && c->slot[i].length == val) {
                                found = &c->slot[i];
                                found->refCount++;
                                break;
                            }
                        }
                    }
                    if (found == NULL) {
                        i = Ctz_020dce14(~c->used);
                        if (i < 15) {
                            ie = OS_DisableInterrupts();
                            c->used |= 1 << i;
                            {
                                WFSBlock *n = Slot_020dce14(c, i);
                                n->refCount = 1;
                                n->address = f4;
                                n->length = val;
                                WBT_RegisterBlock((WCtx_w189_WBT_RegisterBlock *)c->q, (WBTBlockInfoList *)n, i + 0x10001, NULL, NULL, n->length);
                                n->pendingPacket = 0;
                                OS_RestoreInterrupts(ie);
                                r0.addr = n->address;
                            }
                            r0.len = Block_020dce14(c);
                            r0.buf = NULL;
                            WFSi_ParentRequestRom((UnkStruct_020dcdf4 *)c, (u32)&r0);
                        } else {
                            OS_Terminate();
                        }
                    }
                    c->f480 |= 1 << aid;
                    ((WFSMessage *)((u8 *)c + off + 0x484))->arg = i + 0x10001;
                }
                c->f478 |= 1 << aid;
                break;
            }
            case 2: {
                u32 id;
                u32 k;
                ie = OS_DisableInterrupts();
                id = p->arg;
                k = id - 0x10001;
                if (k < 15) {
                    s = &c->slot[k];
                    if (--s->refCount <= 0) {
                        WBT_UnregisterBlock((WCtx_w189_WBT_UnregisterBlock *)c->q, id);
                        c->used &= ~(1 << k);
                    }
                }
                c->f480 |= 1 << aid;
                OS_RestoreInterrupts(ie);
                break;
            }
            }
            break;
        case 0xd: {
            UnkData_020dce14 *d = (UnkData_020dce14 *)&m->info;
            u32 k;
            d->f8 = 0;
            k = *(u32 *)d - 0x10001;
            if (k < 15) {
                s32 len;
                u32 rem;
                s = &c->slot[k];
                len = d->len;
                old = s->pendingPacket;
                {
                    u32 o = (s->pendingPacket = d->f4) * len;
                    r.addr = s->address + o;
                    rem = s->length - o;
                }
                r.len = (u32)len > rem ? rem : len;
                r.buf = NULL;
                WFSi_ParentRequestRom((UnkStruct_020dcdf4 *)c, (u32)&r);
                {
                    u32 o = len * old;
                    r.addr = s->address + o;
                    rem = s->length - o;
                }
                if ((u32)len > rem) {
                    len = rem;
                }
                r.buf = c->buf;
                r.len = len;
                WFSi_ParentRequestRom((UnkStruct_020dcdf4 *)c, (u32)&r);
                if (r.buf != NULL) {
                    d->f4 = old;
                    d->f8 = (u32)r.buf;
                }
            }
            break;
        }
        }
        break;
    }
}

void WFS_CallParentConnectHook(void) {
}

void WFS_CallParentDisconnectHook(s32 p0, u8 *p1) {
    s32 t0 = (1 << *(u32 *)p1);
    *(u32 *)((u8 *)p0 + 0x474) = (~(1 << *(u32 *)p1) & *(u32 *)((u8 *)p0 + 0x474));
    ((s32 (*)())WBT_CancelCommand)(((u8 *)p0 + 0x750), t0, 0x750);
}

#pragma thumb reset

/* 9-byte command header (copied into node->data) */

#pragma thumb on

static inline UnkNode_020dd104 *PopFree(UnkStruct_020dd104 *p) {
    UnkNode_020dd104 *n = p->freeList;
    if (n != NULL) {
        p->freeList = n->next;
        n->next = NULL;
    }
    return n;
}

static inline void Enqueue(UnkStruct_020dd104 *p, UnkNode_020dd104 *n, int mask) {
    n->kind = 10;
    ((void (*)(void *, void *, u16, void *))WBT_PostCommand)(p->q, n, mask, WFSi_ParentEventCallback);
}

static inline void SendCmd(UnkStruct_020dd104 *p, u32 type, u32 val, u16 mask) {
    WFSMessage h;
    UnkNode_020dd104 *n;
    int len = (p->fa3c == 0 ? p->fa42 : p->fa40) + 14;
    h.type = type;
    h.arg = val;
    h.value = (val != 0);
    h.packetLengthHigh = (u8)(len >> 8);
    h.packetLengthLow = len;
    n = PopFree(p);
    if (n != NULL) {
        u8 *d = n->data;
        d[9] = 9;
        MI_CpuCopy8(&h, d, 9);
        Enqueue(p, n, mask);
    }
}

void WFS_CallParentPacketSendHook(UnkStruct_020dd104 *p, WFSSection *a) {
    if (p->fe28 == 0) {
        u32 t;
        p->f480 &= p->f474;
        p->f47c &= p->f474;
        p->f478 &= p->f474;
        p->f54c &= p->f474;
        if (p->f544 != 0 && p->f010 == 0) {
        p->f544 = 0;
        WBT_SetPacketLength((WBTContext *)p->q, p->f548, 14);
        t = p->f54c;
        if (t != 0) {
            SendCmd(p, 1, 0, t);
            p->fe28 = 1;
            p->f54c = 0;
        }
        } else {
        u32 m = p->f480;
        if (m != 0) {
            WFSMessage *e = NULL;
            u32 all = p->f47c;
            BOOL full = (all != 0 && (all & m) == all) ? TRUE : FALSE;
            int i;
            if (full) {
                m = all;
            } else {
                m &= ~all;
            }
            for (i = 0;; i++) {
                int bit = 1 << i;
                if (bit > (int)m) {
                    break;
                }
                if (bit & m) {
                    if (e == NULL) {
                        e = &p->ent[i];
                    } else if (e->type != p->ent[i].type || e->arg != p->ent[i].arg) {
                        m &= ~bit;
                    }
                }
            }
            if (full && m != all) {
                p->f47c = 0;
            }
            if (e != NULL) {
                switch (e->type) {
                case 0:
                    SendCmd(p, 1, e->arg, m);
                    break;
                case 2:
                    SendCmd(p, 3, e->arg, m);
                    p->f478 &= ~m;
                    break;
                }
                p->fe28 = 1;
                p->f480 &= ~m;
            }
        }
        }
    }

    a->length = WBT_CallPacketSendHook((WBTContext *)p->q, (u8 *)a->offset, a->length, 1);
}

void WFS_CallParentPacketRecvHook(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())MATH_CountLeadingZerosFunc)(((*(u32 *)((u8 *)p1 + 0x8) - 0x1) & ~*(u32 *)((u8 *)p1 + 0x8)), ~*(u32 *)((u8 *)p1 + 0x8));
    s32 t1 = *(u32 *)p1;
    s32 t2 = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x474) = (*(u32 *)((u8 *)p0 + 0x474) | (1 << (0x20 - t0)));
    WBT_CallPacketRecvHook((UnkCtx_020dc4f4 *)((u8 *)p0 + 0x750), (0x20 - t0), (const u8 *)t1, t2);
}

void WFS_InitParentContext(UnkStruct_020dd458 *p, u32 a, u32 b, u32 c, u32 d) {
    int i;
    UnkNode_020dd458 *n;
    MI_CpuFill8(p, 0, sizeof(UnkStruct_020dd458));
    p->f000 = a;
    p->f004 = b;
    p->f470 = c;
    p->f548 = d;
    p->f414 = 0;
    p->f418 = 0;
    p->f47c = 0;
    p->f480 = 0;
    p->fe28 = 0;
    p->f474 = 1;
    p->f478 = 0;
    p->f544 = 0;
    p->f54c = 0;
    p->f010 = 0;
    p->f008 = 0;
    p->f00c = 0;
    ((void (*)(void *, void *, void *))WBT_InitContext)(p->q, p, WFSi_ParentEventCallback);
    i = 2;
    n = p->nodes;
    while (--i >= 0) {
        n->next = p->freeList;
        p->freeList = n;
        n++;
    }
    p->fa3c = 0;
    p->fa42 = d - 14;
    p->fa40 = 0;
}

void WFS_EndParentContext(WFSParentContext *p) {
    if (p->romReader != NULL) {
        p->romHook(p->romReader, 0);
        p->allocator->free(p->allocator->userData, p->romReader);
        p->romReader = NULL;
    }
    WBT_ResetContext((WBTContext *)((u8 *)&p->wbt), 0);
    if (p->table.buffer != NULL) {
        p->allocator->free(p->allocator->userData, p->table.buffer);
        p->table.buffer = NULL;
        p->table.length = 0;
    }
}

BOOL WFSi_RegisterParentTable(WFSParentContext *p, u32 a, u32 b, u32 c) {
    BOOL ret = FALSE;
    if (p->table.buffer == NULL && WFSi_BuildTable((WFSTable *)((u8 *)&p->table), (Alloc_020dca88 *)p->allocator, (Reader_020dca88 *)a, b, c)) {
        WBT_RegisterBlock((WCtx_w189_WBT_RegisterBlock *)((u8 *)&p->wbt), (WBTBlockInfoList *)((u8 *)&p->tableBlock), 0x20000, 0, p->table.buffer, p->table.length);
        ret = TRUE;
    }
    return ret;
}

s32 WFSi_GetParentPacketSize(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x548);
}

void WFSi_SetParentPacketSize(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0x548) = p1;
    *(u32 *)((u8 *)p0 + 0x544) = 1;
    OS_RestoreInterrupts(t0);
}

void WFSi_SetParentSyncBitmap(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0x47c) = ((s32)p1 & ~1);
    ((s32 (*)())OS_RestoreInterrupts)(t0, 0x47c);
}

#pragma thumb reset

