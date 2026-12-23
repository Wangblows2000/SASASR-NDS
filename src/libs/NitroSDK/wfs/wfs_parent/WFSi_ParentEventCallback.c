#include <nitro/types.h>

typedef struct {
    u32 type : 4;
    u32 hi : 4;
    u32 val : 24;
    u32 f4;
    u8 lo;
    u8 pad9[3];
} UnkInfo_020dce14;

typedef struct {
    u32 type : 4;
    u32 pad : 28;
    u32 f4;
    u32 f8;
    s16 len;
} UnkData_020dce14;

typedef struct {
    s32 kind;
    s32 cmd;
    u16 h8;
    u16 bits;
    u8 padc[8];
    UnkInfo_020dce14 info;
} UnkMsg_020dce14;

typedef struct {
    u8 ent[0x34];
    s32 refs;
    u32 base;
    u32 size;
    u32 cur;
} UnkSlot_020dce14;

typedef struct {
    u32 addr;
    u32 len;
    void *buf;
} UnkReq_020dce14;

typedef struct {
    u8 pad0[0x10];
    s32 used;
    UnkSlot_020dce14 slot[15];
    u8 pad410[0x478 - 0x410];
    u32 f478;
    u8 pad47c[4];
    u32 f480;
    UnkInfo_020dce14 peer[16];
    u32 err;
    u8 pad548[4];
    u32 errmask;
    u8 buf[0x200];
    u8 q[0x2ec];
    s32 sel;
    s16 a;
    s16 b;
    u8 pada44[0xe28 - 0xa44];
    u32 fe28;
    u8 pade2c[0xee8 - 0xe2c];
    u32 fee8;
} UnkCtx_020dce14;

u32 MATH_CountLeadingZerosFunc(u32 v);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void OS_Terminate(void);
BOOL WBT_RegisterBlock(void *q, void *e, u32 id, const void *info, u8 *data, u32 f4);
void WBT_UnregisterBlock(void *q, u32 id);
void WFSi_ParentRequestRom(UnkCtx_020dce14 *c, UnkReq_020dce14 *r);

static inline u32 Ctz_020dce14(u32 v)
{
    return 32 - MATH_CountLeadingZerosFunc(~v & (v - 1));
}

static inline s32 Block_020dce14(UnkCtx_020dce14 *c)
{
    return c->sel == 0 ? c->b : c->a;
}

static inline UnkSlot_020dce14 *Slot_020dce14(UnkCtx_020dce14 *c, s32 i) { return &c->slot[i]; }
#pragma thumb on
void WFSi_ParentEventCallback(UnkCtx_020dce14 *c, UnkMsg_020dce14 *m)
{
    UnkReq_020dce14 r0;
    UnkReq_020dce14 r;
    u32 ie;
    u32 aid;
    UnkSlot_020dce14 *s;
    UnkInfo_020dce14 *p;
    UnkSlot_020dce14 *found;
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
            off = aid * sizeof(UnkInfo_020dce14);
            *(UnkInfo_020dce14 *)((u8 *)c->peer + off) = *p;
            switch (p->type) {
            case 0: {
                u32 f4 = p->f4;
                u32 val = p->val;
                u32 id = (p->hi << 8) | p->lo;
                if (c->err != 0 || id != Block_020dce14(c) + 0xe) {
                    c->err = 1;
                    c->errmask |= 1 << aid;
                } else {
                    found = NULL;
                    for (i = 0; (1 << i) <= c->used; i++) {
                        if ((1 << i) & c->used) {
                            if (c->slot[i].base == f4 && c->slot[i].size == val) {
                                found = &c->slot[i];
                                found->refs++;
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
                                UnkSlot_020dce14 *n = Slot_020dce14(c, i);
                                n->refs = 1;
                                n->base = f4;
                                n->size = val;
                                WBT_RegisterBlock(c->q, n, i + 0x10001, NULL, NULL, n->size);
                                n->cur = 0;
                                OS_RestoreInterrupts(ie);
                                r0.addr = n->base;
                            }
                            r0.len = Block_020dce14(c);
                            r0.buf = NULL;
                            WFSi_ParentRequestRom(c, &r0);
                        } else {
                            OS_Terminate();
                        }
                    }
                    c->f480 |= 1 << aid;
                    ((UnkInfo_020dce14 *)((u8 *)c + off + 0x484))->f4 = i + 0x10001;
                }
                c->f478 |= 1 << aid;
                break;
            }
            case 2: {
                u32 id;
                u32 k;
                ie = OS_DisableInterrupts();
                id = p->f4;
                k = id - 0x10001;
                if (k < 15) {
                    s = &c->slot[k];
                    if (--s->refs <= 0) {
                        WBT_UnregisterBlock(c->q, id);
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
                old = s->cur;
                {
                    u32 o = (s->cur = d->f4) * len;
                    r.addr = s->base + o;
                    rem = s->size - o;
                }
                r.len = (u32)len > rem ? rem : len;
                r.buf = NULL;
                WFSi_ParentRequestRom(c, &r);
                {
                    u32 o = len * old;
                    r.addr = s->base + o;
                    rem = s->size - o;
                }
                if ((u32)len > rem) {
                    len = rem;
                }
                r.buf = c->buf;
                r.len = len;
                WFSi_ParentRequestRom(c, &r);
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
#pragma thumb reset
