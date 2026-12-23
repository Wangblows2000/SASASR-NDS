// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptLibrary.h"
#include "engine/Script/ScriptVm.h"
#include "engine/Sprite/CellInfo.h"

#pragma thumb on

s32 ScriptLibrary_AddPackage(void *t, UnkHdr_02053f44 *h) {
    ScriptEntry *e = (ScriptEntry *)((u8 *)&h->f8 + h->f8);
    s32 n;
    s32 i;
    h->f20 = (s32)((u8 *)&h->f20 + h->f20);
    h->f8 = (s32)e;
    n = 0;
    for (i = 0; i < h->fc; i++) {
        (*(s32 *)&e->name) = (s32)((u8 *)&(*(s32 *)&e->name) + (s32)e->name);
        (*(s32 *)&e->program) = (s32)((u8 *)&(*(s32 *)&e->program) + (s32)e->program);
        (*(s32 *)&e->package) = (s32)((u8 *)&(*(s32 *)&e->package) + (s32)e->package);
        (*(s32 *)&e->left) = 0;
        (*(s32 *)&e->right) = 0;
        (*(s32 *)&e->parent) = 0;
        e->height = 0;
        ScriptLibrary_Insert((ScriptLibrary *)t, e);
        ScriptProgram_Relocate((ScriptProgram *)(s32)e->program);
        e++;
        n++;
    }
    return n;
}

#pragma thumb reset

#undef NULL
#define NULL 0
extern "C" {

static inline UnkTNode_w15 *TLeftmost_w15(UnkTNode_w15 *n) {
    UnkTNode_w15 *l;
    while (n != NULL) {
        l = n->left;
        if (l == NULL) {
            break;
        }
        n = l;
    }
    return n;
}

static inline UnkTNode_w15 *TNext_w15(UnkTNode_w15 *n) {
    UnkTNode_w15 *p;
    if (n->right != NULL) {
        return TLeftmost_w15(n->right);
    }
    if (n->parent != NULL) {
        while (n->parent != NULL) {
            p = n->parent;
            if (p->left == n) {
                return p;
            }
            n = p;
        }
    }
    return NULL;
}

}

#pragma thumb on

/* set iterator: member n is scalar-replaced, giving the target's register split */
struct TIter_02053fac {
    UnkTNode_w15 *n;
    void Inc() { n = TNext_w15(n); }
};

extern "C" void ScriptLibrary_RemovePackage(UnkTree_w15 *t, UnkArg_02053fac *a) {
    TIter_02053fac it;
    UnkTNode_w15 *k = a->n;
    it.n = TLeftmost_w15(t->root);
    while (it.n != NULL) {
        UnkTNode_w15 *cur = it.n;
        it.Inc();
        if (k->f18 == cur->f18) {
            ScriptLibrary_Remove((W10AvlTree *)t, (W10AvlNode *)cur);
        }
    }
}

#pragma thumb reset

/* binary tree keyed by u32 at +0x10 (0x2054xxx set container) */

#pragma thumb on

ScriptEntry *ScriptLibrary_Find(ScriptLibrary *t, u32 k) {
    ScriptEntry *n = t->root;
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->key;
        eq = FALSE;
        if (!(nk < k) && !(k < nk)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (nk < k) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

#pragma thumb reset

/* binary tree keyed by u32 at +0x10 (0x2054xxx set container) */

#pragma thumb on

BOOL ScriptLibrary_Insert(ScriptLibrary *t, ScriptEntry *nn) {
    ScriptEntry *n = t->root;
    if (n == NULL) {
        t->root = nn;
        return TRUE;
    }
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->key;
        eq = FALSE;
        if (!(nk < nn->key) && !(nn->key < nk)) {
            eq = TRUE;
        }
        if (eq) {
            return FALSE;
        }
        if (nk < nn->key) {
            if (n->right != NULL) {
                n = n->right;
            } else {
                n->right = nn;
                nn->parent = n;
                break;
            }
        } else {
            if (n->left != NULL) {
                n = n->left;
            } else {
                n->left = nn;
                nn->parent = n;
                break;
            }
        }
    }
    ScriptLibrary_Rebalance(t, (W10AvlNode *)n);
    return TRUE;
}

static inline W10AvlNode *Rightmost(W10AvlNode *n) {
    W10AvlNode *r;
    while (n != NULL) {
        r = n->right;
        if (r == NULL) {
            break;
        }
        n = r;
    }
    return n;
}

BOOL ScriptLibrary_Remove(W10AvlTree *t, W10AvlNode *n) {
    W10AvlNode **link;
    BOOL both;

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
    both = FALSE;
    if (n->left != NULL && n->right != NULL) {
        both = TRUE;
    }
    if (both) {
        W10AvlNode *m = Rightmost(n->left);
        if (m == n->left) {
            *link = m;
            m->parent = n->parent;
            m->right = n->right;
            if (m->right != NULL) {
                m->right->parent = m;
            }
            ScriptLibrary_Rebalance((ScriptLibrary *)t, m);
        } else {
            W10AvlNode *p = m->parent;
            p->right = m->left;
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
            ScriptLibrary_Rebalance((ScriptLibrary *)t, p);
        }
    } else {
        if (n->left != NULL) {
            *link = n->left;
            n->left->parent = n->parent;
            ScriptLibrary_Rebalance((ScriptLibrary *)t, n->parent);
        } else if (n->right != NULL) {
            *link = n->right;
            n->right->parent = n->parent;
            ScriptLibrary_Rebalance((ScriptLibrary *)t, n->parent);
        } else {
            *link = NULL;
            ScriptLibrary_Rebalance((ScriptLibrary *)t, n->parent);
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
void ScriptLibrary_Rebalance(ScriptLibrary *t, W10AvlNode *n) {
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
            pp = (W10AvlNode **)&t->root;
        }
        bal = Balance(n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (BalanceLeft(n) >= 0) {
                        p = *pp;
                        n = RotateRight(pp, p, p->left);
                    } else {
                        n = ((W10AvlNode * (*)(ScriptLibrary *, W10AvlNode **))ScriptLibrary_RotateLeftRight)(t, pp);
                    }
                } else {
                    if (BalanceRight(n) <= 0) {
                        p = *pp;
                        n = RotateLeft(pp, p, p->right);
                    } else {
                        n = ((W10AvlNode * (*)(ScriptLibrary *, W10AvlNode **))ScriptLibrary_RotateRightLeft)(t, pp);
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

/* left-right double rotation at *pp */
void ScriptLibrary_RotateLeftRight(ScriptLibrary *t, W10AvlNode **pp) {
    W10AvlNode *m, *l, *top, *ml, *mr;
    top = *pp;
    l = top->left;
    m = l->right;
    ml = m->left;
    mr = m->right;
    *pp = m;
    m->parent = top->parent;
    m->left = l;
    l->parent = m;
    m->right = top;
    top->parent = m;
    l->right = ml;
    if (ml != NULL) {
        ml->parent = l;
    }
    top->left = mr;
    if (mr != NULL) {
        mr->parent = top;
    }
    W10Avl_UpdateHeight(l);
    W10Avl_UpdateHeight(top);
    W10Avl_UpdateHeight(m);
}

/* right-left double rotation at *pp */
void ScriptLibrary_RotateRightLeft(ScriptLibrary *t, W10AvlNode **pp) {
    W10AvlNode *m, *top, *r, *ml, *mr;
    top = *pp;
    r = top->right;
    m = r->left;
    ml = m->left;
    mr = m->right;
    *pp = m;
    m->parent = top->parent;
    m->left = top;
    top->parent = m;
    m->right = r;
    r->parent = m;
    top->right = ml;
    if (ml != NULL) {
        ml->parent = top;
    }
    r->left = mr;
    if (mr != NULL) {
        mr->parent = r;
    }
    W10Avl_UpdateHeight(top);
    W10Avl_UpdateHeight(r);
    W10Avl_UpdateHeight(m);
}

#pragma thumb reset

