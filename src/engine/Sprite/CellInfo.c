#include <nitro/types.h>
#include "engine/Sprite/CellInfo.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSystem/g2d/g2d_NOB_load.h"

#pragma thumb on

UnkNode_0203def0 *CellInfoCache_Find(NameHash k) {
    UnkNode_0203def0 *n = (*(UnkNode_0203def0 * *)&sCellInfoTree);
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

BOOL CellInfoTree_Insert(W10AvlTree *t, W10AvlNode *node) {
    W10AvlNode *n = t->root;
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
    CellInfoTree_Rebalance(t, n);
    return TRUE;
}

BOOL CellInfoTree_Remove(W10AvlTree *t, W10AvlNode *n)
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
            CellInfoTree_Rebalance(t, m);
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
            CellInfoTree_Rebalance(t, mp);
        }
    } else {
        if (n->left != NULL) {
            *link = n->left;
            n->left->parent = n->parent;
            CellInfoTree_Rebalance(t, n->parent);
        } else if (n->right != NULL) {
            *link = n->right;
            n->right->parent = n->parent;
            CellInfoTree_Rebalance(t, n->parent);
        } else {
            *link = NULL;
            CellInfoTree_Rebalance(t, n->parent);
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
void CellInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n) {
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
                        n = ((W10AvlNode * (*)(W10AvlTree *, W10AvlNode **))CellInfoTree_RotateLeftRight)(t, pp);
                    }
                } else {
                    if (BalanceRight(n) <= 0) {
                        p = *pp;
                        n = RotateLeft(pp, p, p->right);
                    } else {
                        n = ((W10AvlNode * (*)(W10AvlTree *, W10AvlNode **))CellInfoTree_RotateRightLeft)(t, pp);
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

void CellInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp) {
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

void CellInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp) {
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

UnkStruct_0203e338 *CellInfo_ctor(UnkStruct_0203e338 *p, void *b, NameHash k) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = 0;
    p->f14 = k;
    NNS_G2dGetUnpackedCellBank((s32)b, (u8 *)&p->f10);
    return p;
}

void CellInfo_dtor(void) {
}

#pragma thumb reset

