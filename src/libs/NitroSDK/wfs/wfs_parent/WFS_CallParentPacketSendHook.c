#include <nitro/types.h>
#include "w104/blk.h"

typedef struct UnkStruct_020dd104 {
    u8 pad000[0x10];
    u32 f010;              /* 0x010 */
    u8 pad014[0x474 - 0x14];
    u32 f474;              /* 0x474 */
    u32 f478;              /* 0x478 */
    u32 f47c;              /* 0x47c */
    u32 f480;              /* 0x480 */
    UnkEnt_020dd104 ent[16]; /* 0x484 */
    u8 pad544[0x544 - 0x544];
    u32 f544;              /* 0x544 */
    u32 f548;              /* 0x548 */
    u32 f54c;              /* 0x54c */
    u8 pad550[0x750 - 0x550];
    u8 q[4];               /* 0x750 */
    UnkNode_020dd104 *freeList; /* 0x754 */
    u8 pad758[0xa3c - 0x758];
    u32 fa3c;              /* 0xa3c */
    s16 fa40;              /* 0xa40 */
    s16 fa42;              /* 0xa42 */
    u8 pada44[0xe28 - 0xa44];
    u32 fe28;              /* 0xe28 */
} UnkStruct_020dd104;

typedef struct { u32 a; u32 b; } UnkArg_020dd104;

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
    WBT_PostCommand(p->q, n, mask, WFSi_ParentEventCallback);
}

static inline void SendCmd(UnkStruct_020dd104 *p, u32 type, u32 val, u16 mask) {
    UnkHdr_020dd104 h;
    UnkNode_020dd104 *n;
    int len = (p->fa3c == 0 ? p->fa42 : p->fa40) + 14;
    h.type = type;
    h.val = val;
    h.flag = (val != 0);
    h.hi = (u8)(len >> 8);
    h.lo = len;
    n = PopFree(p);
    if (n != NULL) {
        u8 *d = n->data;
        d[9] = 9;
        MI_CpuCopy8(&h, d, 9);
        Enqueue(p, n, mask);
    }
}

void WFS_CallParentPacketSendHook(UnkStruct_020dd104 *p, UnkArg_020dd104 *a) {
    if (p->fe28 == 0) {
        u32 t;
        p->f480 &= p->f474;
        p->f47c &= p->f474;
        p->f478 &= p->f474;
        p->f54c &= p->f474;
        if (p->f544 != 0 && p->f010 == 0) {
        p->f544 = 0;
        WBT_SetPacketLength(p->q, p->f548, 14);
        t = p->f54c;
        if (t != 0) {
            SendCmd(p, 1, 0, t);
            p->fe28 = 1;
            p->f54c = 0;
        }
        } else {
        u32 m = p->f480;
        if (m != 0) {
            UnkEnt_020dd104 *e = NULL;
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
                    } else if (e->type != p->ent[i].type || e->val != p->ent[i].val) {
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
                    SendCmd(p, 1, e->val, m);
                    break;
                case 2:
                    SendCmd(p, 3, e->val, m);
                    p->f478 &= ~m;
                    break;
                }
                p->fe28 = 1;
                p->f480 &= ~m;
            }
        }
        }
    }

    a->b = WBT_CallPacketSendHook(p->q, a->a, a->b, 1);
}

#pragma thumb reset
