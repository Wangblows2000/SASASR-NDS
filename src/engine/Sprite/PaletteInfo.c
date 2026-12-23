#include <nitro/types.h>
#include "engine/Sprite/PaletteInfo.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/CellInfo.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"
#include "libs/NitroSystem/g2d/g2d_NCL_load.h"
#include "libs/NitroSystem/g2d/g2d_OAM.h"
#include "libs/NitroSystem/g2d/g2d_PaletteTable.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#endif

#pragma thumb on

UnkNode_0203f5e0 *PaletteInfoCache_Find(NameHash k) {
    UnkNode_0203f5e0 *n = (*(UnkNode_0203f5e0 * *)&sPaletteInfoTree);
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->key;
        eq = FALSE;
        if (!(nk < k.hash) && !(k.hash < nk)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (nk < k.hash) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

BOOL PaletteInfoTree_Insert(UnkTree_0203f61c *t, UnkStruct_0203f61c *node) {
    UnkStruct_0203f61c *n = t->root;
    if (n == NULL) {
        t->root = node;
        return TRUE;
    }
    while (n != NULL) {
        BOOL eq;
        u32 nk;
        u32 k;
        k = *(volatile u32 *)&node->key;
        nk = n->key;
        eq = FALSE;
        if (!(nk < k) && !(k < nk)) {
            eq = TRUE;
        }
        if (eq) {
            return FALSE;
        }
        if (nk < k) {
            if (n->right != NULL) {
                n = n->right;
            } else {
                n->right = node;
                node->parent = n;
                break;
            }
        } else {
            if (n->left != NULL) {
                n = n->left;
            } else {
                n->left = node;
                node->parent = n;
                break;
            }
        }
    }
    PaletteInfoTree_Rebalance((W10AvlTree *)t, (W10AvlNode *)n);
    return TRUE;
}

BOOL PaletteInfoTree_Remove(W10AvlTree *t, W10AvlNode *n)
{
    W10AvlNode **link;
    W10AvlNode *m;
    W10AvlNode *mp;
    BOOL two;

    if (n == NULL) {
        return FALSE;
    }
    if (n->parent != NULL) {
        if (n->parent->left == n) {
            link = &n->parent->left;
        } else {
            link = &n->parent->right;
        }
    } else {
        if (t->root != n) {
            return FALSE;
        }
        link = &t->root;
    }
    two = FALSE;
    if (n->left != NULL && n->right != NULL) {
        two = TRUE;
    }
    if (two) {
        m = n->left;
        while (m != NULL) {
            mp = m->right;
            if (mp == NULL) {
                break;
            }
            m = mp;
        }
        if (m == n->left) {
            *link = m;
            m->parent = n->parent;
            m->right = n->right;
            if (m->right != NULL) {
                m->right->parent = m;
            }
            PaletteInfoTree_Rebalance(t, m);
        } else {
            mp = m->parent;
            mp->right = m->left;
            if (m->left != NULL) {
                m->left->parent = m->parent;
            }
            *link = m;
            m->parent = n->parent;
            m->left = n->left;
            if (m->left != NULL) {
                m->left->parent = m;
            }
            m->right = n->right;
            if (m->right != NULL) {
                m->right->parent = m;
            }
            PaletteInfoTree_Rebalance(t, mp);
        }
    } else {
        if (n->left != NULL) {
            *link = n->left;
            n->left->parent = n->parent;
            PaletteInfoTree_Rebalance(t, n->parent);
        } else if (n->right != NULL) {
            *link = n->right;
            n->right->parent = n->parent;
            PaletteInfoTree_Rebalance(t, n->parent);
        } else {
            *link = NULL;
            PaletteInfoTree_Rebalance(t, n->parent);
        }
    }
    n->left = NULL;
    n->right = NULL;
    n->parent = NULL;
    n->height = 0;
    return TRUE;
}

/* Each helper refreshes a node's height from its children. The Balance
 * variants also return left height - right height. */
static inline s32 Balance(W10AvlNode *n) {
    W10AvlNode *l;
    s32 lh;
    s32 rh;
    W10AvlNode *r;
    l = n->left;
    lh = 0;
    rh = 0;
    r = n->right;
    if (l != NULL) {
        lh = l->height + 1;
    }
    if (r != NULL) {
        rh = r->height + 1;
    }
    if (lh > rh) {
        n->height = lh;
    } else {
        n->height = rh;
    }
    return lh - rh;
}

static inline s32 BalanceLeft(W10AvlNode *n) {
    W10AvlNode *l;
    s32 lh;
    s32 rh;
    W10AvlNode *c;
    W10AvlNode *r;
    c = n->left;
    l = c->left;
    lh = 0;
    rh = 0;
    r = c->right;
    if (l != NULL) {
        lh = l->height + 1;
    }
    if (r != NULL) {
        rh = r->height + 1;
    }
    if (lh > rh) {
        c->height = lh;
    } else {
        c->height = rh;
    }
    return lh - rh;
}

static inline s32 BalanceRight(W10AvlNode *n) {
    W10AvlNode *l;
    s32 lh;
    s32 rh;
    W10AvlNode *c;
    W10AvlNode *r;
    c = n->right;
    l = c->left;
    lh = 0;
    rh = 0;
    r = c->right;
    if (l != NULL) {
        lh = l->height + 1;
    }
    if (r != NULL) {
        rh = r->height + 1;
    }
    if (lh > rh) {
        c->height = lh;
    } else {
        c->height = rh;
    }
    return lh - rh;
}

static inline void UpdateHeight(W10AvlNode *n) {
    W10AvlNode *l;
    W10AvlNode *r;
    s32 rh;
    s32 lh;
    l = n->left;
    lh = 0;
    rh = 0;
    r = n->right;
    if (l != NULL) {
        lh = l->height + 1;
    }
    if (r != NULL) {
        rh = r->height + 1;
    }
    if (lh > rh) {
        n->height = lh;
    } else {
        n->height = rh;
    }
}

static inline W10AvlNode *RotateRight(W10AvlNode **pp, W10AvlNode *top, W10AvlNode *c) {
    W10AvlNode *b = c->right;
    *pp = c;
    c->parent = top->parent;
    c->right = top;
    top->parent = c;
    top->left = b;
    if (b != NULL) {
        b->parent = top;
    }
    UpdateHeight(top);
    UpdateHeight(c);
    return c;
}

static inline W10AvlNode *RotateLeft(W10AvlNode **pp, W10AvlNode *top, W10AvlNode *c) {
    W10AvlNode *b = c->left;
    *pp = c;
    c->parent = top->parent;
    c->left = top;
    top->parent = c;
    top->right = b;
    if (b != NULL) {
        b->parent = top;
    }
    UpdateHeight(top);
    UpdateHeight(c);
    return c;
}

/* AVL rebalance from n up to the root */
void PaletteInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n) {
    W10AvlNode **pp;
    W10AvlNode *p; /* parent, then rotation top: sharing it fixes the registers */
    s32 bal;

    while (n != NULL) {
        p = n->parent;
        if (p != NULL) {
            if (p->left == n) {
                pp = &p->left;
            } else {
                pp = &p->right;
            }
        } else {
            pp = &t->root;
        }
        bal = Balance(n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (BalanceLeft(n) >= 0) {
                        p = *pp;
                        n = RotateRight(pp, p, p->left);
                    } else {
                        n = PaletteInfoTree_RotateLeftRight(t, pp);
                    }
                } else {
                    if (BalanceRight(n) <= 0) {
                        p = *pp;
                        n = RotateLeft(pp, p, p->right);
                    } else {
                        n = PaletteInfoTree_RotateRightLeft(t, pp);
                    }
                }
                bal = Balance(n);
            }
        }
        n = n->parent;
    }
}

#pragma thumb reset

static inline void W10Avl_UpdateHeight(W10AvlNode *n) {
    W10AvlNode *l = n->left;
    s32 lh = 0;
    s32 rh = 0;
    W10AvlNode *r = n->right;
    if (l != NULL) {
        lh = l->height + 1;
    }
    if (r != NULL) {
        rh = r->height + 1;
    }
    if (lh > rh) {
        n->height = lh;
    } else {
        n->height = rh;
    }
}

#pragma thumb on

W10AvlNode *PaletteInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp) {
    W10AvlNode *c, *b, *a, *cl, *cr;
    a = *pp;
    b = a->left;
    c = b->right;
    cl = c->left;
    cr = c->right;
    *pp = c;
    c->parent = a->parent;
    c->left = b;
    b->parent = c;
    c->right = a;
    a->parent = c;
    b->right = cl;
    if (cl != NULL) {
        cl->parent = b;
    }
    a->left = cr;
    if (cr != NULL) {
        cr->parent = a;
    }
    W10Avl_UpdateHeight(b);
    W10Avl_UpdateHeight(a);
    W10Avl_UpdateHeight(c);
    return c;
}

W10AvlNode *PaletteInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp) {
    W10AvlNode *c, *a, *b, *cl, *cr;
    a = *pp;
    b = a->right;
    c = b->left;
    cl = c->left;
    cr = c->right;
    *pp = c;
    c->parent = a->parent;
    c->left = a;
    a->parent = c;
    c->right = b;
    b->parent = c;
    a->right = cl;
    if (cl != NULL) {
        cl->parent = a;
    }
    b->left = cr;
    if (cr != NULL) {
        cr->parent = b;
    }
    W10Avl_UpdateHeight(a);
    W10Avl_UpdateHeight(b);
    W10Avl_UpdateHeight(c);
    return c;
}

UnkStruct_0203fa28 *PaletteInfo_ctor(UnkStruct_0203fa28 *p, void *b, s32 c, s32 d, NameHash e) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = NULL;
    p->f14 = 0;
    p->f4c = 0;
    p->f50 = c;
    p->f54 = d;
    p->f60 = 0;
    p->f64 = e.hash;
    p->f68 = 0;
    NNS_G2dGetUnpackedPaletteData((s32)b, (u8 *)&p->f10);
    if (!NNS_G2dGetUnpackedPaletteCompressInfo((s32)b, (u8 *)&p->f14)) {
        p->f14 = 0;
    }
    NNS_G2dInitializePaletteTable((u16 *)p->f18);
    NNS_G2dInitImagePaletteProxy((NNSG2dImagePaletteProxy *)&p->f38);
    p->f3c = p->f10->bExtendedPlt;
    p->f38 = p->f10->fmt;
    return p;
}

void PaletteInfo_LoadVram(u8 *p0) {
    if ((*(u32 *)((u8 *)p0 + 0x54) & 1) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x68) == 0) {
            s32 t0 = *(u8 *)((u8 *)p0 + 0x60);
            if (t0 == 0) {
                ((s32 (*)())PaletteInfo_AllocAndLoad)(p0, t0);
                *(u8 *)((u8 *)p0 + 0x60) = 1;
            }
        }
    }
    *(u32 *)((u8 *)p0 + 0x68) = (*(u32 *)((u8 *)p0 + 0x68) + 0x1);
}

void PaletteInfo_UnloadVram(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x68) == 1) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x60);
        if (t0 == 1) {
            ((s32 (*)())PaletteInfo_FreeSlots)(p0, t0);
            *(u8 *)((u8 *)p0 + 0x60) = 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x68);
    if (t1 != 0) {
        *(u32 *)((u8 *)p0 + 0x68) = (t1 - 0x1);
    }
}

void PaletteInfo_AllocAndLoad(UnkStruct_0203fae4 *p) {
    u32 *m1;
    u32 mbit;
    u32 *m2;
    u32 blk2;
    u32 n;
    u32 allow;
    u32 mask;
    u16 *data;
    NNSG2dPaletteCompressInfo *t2;
    u32 i;
    u32 bit;
    u32 idx;
    u8 *dst;
    u32 off;
    NNSG2dPaletteData *res2;
    u16 *list;
    u16 v;
    NNSG2dPaletteCompressInfo *t;
    s32 fmt;
    NNSG2dPaletteData *res;
    u32 k;
    u32 j;
    u32 blk;

    m1 = NULL;
    m2 = NULL;
    allow = 0;
    p->f58 = 0;
    p->f5c = 0;
    list = NULL;
    res = p->f10;
    blk = (res->fmt == 3) ? 0x20 : 0x200;
    fmt = res->fmt;
    t = p->f14;
    if (t == NULL) {
        n = (res->szByte + blk - 1) / blk;
    } else {
        n = t->numPalette;
    }
    mask = (1 << n) - 1;
    if (t == NULL && res->bExtendedPlt == 0 && (p->f54 & 2)) {
        n = 0;
        data = res->pRawData;
        mask = 0;
        for (i = 0; i < 0x100; i += 0x10) {
            v = data[i];
            j = i + 1;
            if (fmt == 3 || i == 0) {
                v = data[i + 1];
                j++;
            }
            for (; j < i + 0x10; j++) {
                if (v != data[j]) {
                    mask |= 1 << (i >> 4);
                    n++;
                    break;
                }
            }
        }
    }
    if (res->bExtendedPlt == 0) {
        if (p->f54 == 1) {
            switch (p->f50 & 3) {
            case 1:
                m1 = &sFreeObjPalettesMain;
                break;
            case 2:
                m1 = &sFreeObjPalettesSub;
                break;
            case 3:
                m1 = &sFreeObjPalettesMain;
                m2 = &sFreeObjPalettesSub;
                break;
            }
        }
        if (p->f54 == 2) {
            switch (p->f50 & 3) {
            case 1:
                m1 = &sFreeBgPalettesMain;
                break;
            case 2:
                m1 = &sFreeBgPalettesSub;
                break;
            case 3:
                m1 = &sFreeBgPalettesMain;
                m2 = &sFreeBgPalettesSub;
                break;
            }
        }
    }
    if (m2 != NULL) {
        allow = *m1 & *m2;
    }
    if (allow == 0) {
        p->f58 = PaletteSlots_Alloc((u8 *)m1, n);
        if (m2 != NULL) {
            p->f5c = PaletteSlots_Alloc((u8 *)m2, n);
        }
    } else {
        p->f58 = PaletteSlots_AllocWithin(m1, n, allow);
        if (m2 != NULL) {
            p->f5c = PaletteSlots_AllocWithin(m2, n, allow);
        }
    }

    bit = 1;
    res2 = p->f10;
    off = 0;
    t2 = p->f14;
    idx = 0;
    mbit = 1;
    dst = (u8 *)res2->pRawData;
    if (t2 != NULL) {
        list = t2->pPlttIdxTbl;
    }
    blk2 = (res2->fmt == 3) ? 0x20 : 0x200;
    if (t2 == NULL && res2->bExtendedPlt == 0 && (p->f54 & 2)) {
        blk2 = 0x20;
    }
    NNS_G2dInitializePaletteTable((u16 *)p->f18);
    p->f4c = 0;
    for (k = 0; k < 0x10; k++) {
        if (p->f58 & bit) {
            while (!(mask & mbit)) {
                dst += 0x20;
                idx++;
                mbit <<= 1;
            }
            mbit <<= 1;
            if (list != NULL) {
                idx = *list;
                list++;
            }
            if (idx != k) {
                if (idx != k) {
                    p->f4c = 1;
                }
                ((void (*)(void *, u16, u16))NNS_G2dSetPaletteTableValue)(p->f18, idx, k);
            }
            if (p->f10->bExtendedPlt == 0) {
                if (p->f54 & 1) {
                    if (p->f50 & 1) {
                        GX_LoadOBJPltt((s32)dst, off, blk2);
                    }
                    if (p->f50 & 2) {
                        GXS_LoadOBJPltt((s32)dst, off, blk2);
                    }
                }
                if (p->f54 & 2) {
                    if (p->f50 & 1) {
                        GX_LoadBGPltt((s32)dst, off, blk2);
                    }
                    if (p->f50 & 2) {
                        GXS_LoadBGPltt((s32)dst, off, blk2);
                    }
                }
            }
            idx++;
            dst += blk2;
        }
        off += blk2;
        bit <<= 1;
    }
}

void PaletteInfo_FreeSlots(PaletteInfo *p) {
    u32 *m = NULL;
    if (p->paletteData->bExtendedPlt == 0) {
        if (p->use == 1) {
            switch (p->screens & 3) {
            case 1:
                m = &sFreeObjPalettesMain;
                break;
            case 2:
                m = &sFreeObjPalettesSub;
                break;
            case 3:
                m = &sFreeObjPalettesMain;
                break;
            }
        }
        if (p->use == 2) {
            switch (p->screens & 3) {
            case 1:
                m = &sFreeBgPalettesMain;
                break;
            case 2:
                m = &sFreeBgPalettesSub;
                break;
            case 3:
                m = &sFreeBgPalettesMain;
                break;
            }
        }
    }
#ifdef PLATFORM_DC
    if ((p->slots | p->slotsSub) & 1) {
        *(vu16 *)DC_VRAM_RANGE(0x05000000, 2) = 0;
    }
#else
    if (p->slots & 1) {
        *(vu16 *)0x05000000 = 0;
    }
    if (p->slotsSub & 1) {
        *(vu16 *)0x05000000 = 0;
    }
#endif
    if (p->slots != 0) {
        PaletteSlots_Free((u8 *)m, p->slots);
    }
    if (p->slotsSub != 0) {
        PaletteSlots_Free((u8 *)m, p->slotsSub);
    }
}

u32 PaletteSlots_Alloc(u8 *p0, s32 p1) {
    return PaletteSlots_AllocWithin((u32 *)p0, p1, *(u32 *)p0);
}

u32 PaletteSlots_AllocWithin(u32 *mask, u32 n, u32 allow) {
    u32 count = 0;
    u32 bits = 0;
    u32 avail = *mask & allow;
    u32 bit = 1;
    for (; count < n && bit != 0x10000; bit <<= 1) {
        if (avail & bit) {
            bits |= bit;
            count++;
        }
    }
    if (count != n) {
        return 0;
    }
    *mask &= ~bits;
    return bits;
}

void PaletteSlots_Free(u8 *p0, s32 p1) {
    *(u32 *)p0 = ((s32)p1 | *(u32 *)p0);
}

void PaletteSlots_Init(s32 p0, s32 p1) {
    if (((s32)p0 & 1) != 0) {
        if ((1 & (s32)p1) != 0) {
            *(u32 *)((u8 *)((u8 *)&sFreeBgPalettesMain) + 0x8) = 0xffff;
        }
    }
    if (((s32)p0 & 2) != 0) {
        if ((1 & (s32)p1) != 0) {
            *(u32 *)((u8 *)((u8 *)&sFreeBgPalettesMain) + 0x4) = 0xffff;
        }
    }
    if (((s32)p0 & 1) != 0) {
        if ((2 & (s32)p1) != 0) {
            *(u32 *)((u8 *)&sFreeBgPalettesMain) = 0xffff;
        }
    }
    if (((s32)p0 & 2) != 0) {
        if ((2 & (s32)p1) != 0) {
            *(u32 *)((u8 *)((u8 *)&sFreeBgPalettesMain) + 0xc) = 0xffff;
        }
    }
}

#pragma thumb reset

