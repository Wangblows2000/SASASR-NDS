#include <nitro/types.h>
#include <w10/avl.h>

#pragma thumb on

W10AvlNode *PaletteInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp);
W10AvlNode *PaletteInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp);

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
