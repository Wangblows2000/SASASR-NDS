#include <nitro/types.h>
#include "engine/Sprite/CharInfo.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/AnimatedSprite.h"
#include "engine/Sprite/CellInfo.h"
#include "engine/Sprite/ObjVram.h"
#include "engine/Sprite/PaletteInfo.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"
#include "libs/NitroSystem/g2d/g2d_NCG_load.h"

#pragma thumb on

AnimatedSprite *CharInfoCache_Find(NameHash k) {
    AnimatedSprite *n = (*(AnimatedSprite * *)&sCharInfoTree);
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->unk_48;
        eq = FALSE;
        if (!(nk < k.hash) && !(k.hash < nk)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (nk < k.hash) {
            n = (AnimatedSprite *)n->base.paletteInfo;
        } else {
            n = (AnimatedSprite *)n->base.cellInfo;
        }
    }
    return n;
}

#pragma thumb reset

#pragma opt_loop_invariants off

#pragma thumb on

static inline BOOL Less_0203e414(const AnimatedSprite *a, const AnimatedSprite *b) {
    return (u32)a->unk_48 < (u32)b->unk_48;
}

static inline BOOL Eq_0203e414(const AnimatedSprite *a, const AnimatedSprite *b) {
    BOOL r = FALSE;
    if (!Less_0203e414(a, b) && !Less_0203e414(b, a)) {
        r = TRUE;
    }
    return r;
}

BOOL CharInfoTree_Insert(UnkTree_0203e414 *t, AnimatedSprite *n) {
    AnimatedSprite *p = t->root;
    if (p == NULL) {
        t->root = n;
        return TRUE;
    }
    while (p != NULL) {
        AnimatedSprite *c;
        if (Eq_0203e414(p, n)) {
            return FALSE;
        }
        if (Less_0203e414(p, n)) {
            c = (AnimatedSprite *)p->base.paletteInfo;
            if (c != NULL) {
                p = c;
            } else {
                p->base.paletteInfo = (PaletteInfo *)n;
                n->base.charInfo = (CharInfo *)p;
                break;
            }
        } else {
            c = (AnimatedSprite *)p->base.cellInfo;
            if (c != NULL) {
                p = c;
            } else {
                p->base.cellInfo = (CellInfo *)n;
                n->base.charInfo = (CharInfo *)p;
                break;
            }
        }
    }
    CharInfoTree_Rebalance((W10AvlTree *)t, (W10AvlNode *)p);
    return TRUE;
}

#pragma thumb reset
#pragma opt_loop_invariants reset

#pragma thumb on

BOOL CharInfoTree_Remove(W10AvlTree *t, W10AvlNode *n)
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
            CharInfoTree_Rebalance(t, m);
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
            CharInfoTree_Rebalance(t, mp);
        }
    } else {
        if (n->left != NULL) {
            *link = n->left;
            n->left->parent = n->parent;
            CharInfoTree_Rebalance(t, n->parent);
        } else if (n->right != NULL) {
            *link = n->right;
            n->right->parent = n->parent;
            CharInfoTree_Rebalance(t, n->parent);
        } else {
            *link = NULL;
            CharInfoTree_Rebalance(t, n->parent);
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
void CharInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n) {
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
                        n = ((W10AvlNode * (*)(W10AvlTree *, W10AvlNode **))CharInfoTree_RotateLeftRight)(t, pp);
                    }
                } else {
                    if (BalanceRight(n) <= 0) {
                        p = *pp;
                        n = RotateLeft(pp, p, p->right);
                    } else {
                        n = ((W10AvlNode * (*)(W10AvlTree *, W10AvlNode **))CharInfoTree_RotateRightLeft)(t, pp);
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

void CharInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp) {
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
}

void CharInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp) {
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
}

UnkStruct_0203e820 *CharInfo_ctor(UnkStruct_0203e820 *p, void *b, s32 c, NameHash k) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = NULL;
    p->f38 = 0x1000000;
    p->f3c = 0x1000000;
    p->f40 = c;
    p->f44 = 0;
    p->f45 = 0;
    p->f48 = k;
    p->f4c = 0;
    if (NNS_G2dFindBinaryBlock(b, 0x43504f53) == 0) {
        NNS_G2dInitImageProxy((s32 *)p->f14);
        NNS_G2dGetUnpackedCharacterData((s32)b, (u8 *)&p->f10);
    } else {
        NNS_G2dGetUnpackedBGCharacterData((s32)b, (u8 *)&p->f10);
    }
    DC_FlushRange((void *)(s32)p->f10->pRawData, p->f10->szByte);
    return p;
}

void CharInfo_LoadVram(CharInfo *p) {
    s32 r;
    if (p->useCount == 0) {
        if (p->isLoaded[0] == 0 && (p->screens & 1)) {
            r = ((s32 (*)(int, s32))ObjVram_Alloc)(1, p->charData->szByte);
            ((s32 *)&p->vram)[0] = r;
            if (r != 0x1000000) {
                if (p->charData->mapingType == 0) {
                    NNS_G2dLoadImage2DMapping(p->charData, r, 1, (NNSG2dImageProxy *)((u8 *)&p->imageProxy));
                } else {
                    NNS_G2dLoadImage1DMapping(p->charData, r, 1, (NNSG2dImageProxy *)((u8 *)&p->imageProxy));
                }
            }
            p->isLoaded[0] = 1;
        }
        if (p->isLoaded[1] == 0 && (p->screens & 2)) {
            r = ((s32 (*)(int, s32))ObjVram_Alloc)(2, p->charData->szByte);
            ((s32 *)&p->vram)[1] = r;
            if (r != 0x1000000) {
                if (p->charData->mapingType == 0) {
                    NNS_G2dLoadImage2DMapping(p->charData, r, 2, (NNSG2dImageProxy *)((u8 *)&p->imageProxy));
                } else {
                    NNS_G2dLoadImage1DMapping(p->charData, r, 2, (NNSG2dImageProxy *)((u8 *)&p->imageProxy));
                }
            }
            p->isLoaded[1] = 1;
        }
    }
    p->useCount++;
}

void CharInfo_UnloadVram(UnkStruct_0203e940 *p) {
    if (p->f4c == 1) {
        if ((p->f40 & 1) && p->f44[0] == 1) {
            ObjVram_Free(1, p->f38[0]);
            p->f18[0] = -1;
            p->f44[0] = 0;
        }
        if ((p->f40 & 2) && p->f44[1] == 1) {
            ObjVram_Free(2, p->f38[1]);
            p->f18[1] = -1;
            p->f44[1] = 0;
        }
    }
    if (p->f4c != 0) {
        p->f4c--;
    }
}

#pragma thumb reset

