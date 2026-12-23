#pragma opt_loop_invariants off
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_0203e414 {
    s32 height;
    struct UnkNode_0203e414 *left;
    struct UnkNode_0203e414 *right;
    struct UnkNode_0203e414 *parent;
    u8 pad10[0x48 - 0x10];
    u32 key;
} UnkNode_0203e414;

typedef struct {
    UnkNode_0203e414 *root;
} UnkTree_0203e414;

void CharInfoTree_Rebalance(UnkTree_0203e414 *t, UnkNode_0203e414 *n);

static inline BOOL Less_0203e414(const UnkNode_0203e414 *a, const UnkNode_0203e414 *b) {
    return a->key < b->key;
}

static inline BOOL Eq_0203e414(const UnkNode_0203e414 *a, const UnkNode_0203e414 *b) {
    BOOL r = FALSE;
    if (!Less_0203e414(a, b) && !Less_0203e414(b, a)) {
        r = TRUE;
    }
    return r;
}

BOOL CharInfoTree_Insert(UnkTree_0203e414 *t, UnkNode_0203e414 *n) {
    UnkNode_0203e414 *p = t->root;
    if (p == NULL) {
        t->root = n;
        return TRUE;
    }
    while (p != NULL) {
        UnkNode_0203e414 *c;
        if (Eq_0203e414(p, n)) {
            return FALSE;
        }
        if (Less_0203e414(p, n)) {
            c = p->right;
            if (c != NULL) {
                p = c;
            } else {
                p->right = n;
                n->parent = p;
                break;
            }
        } else {
            c = p->left;
            if (c != NULL) {
                p = c;
            } else {
                p->left = n;
                n->parent = p;
                break;
            }
        }
    }
    CharInfoTree_Rebalance(t, p);
    return TRUE;
}

#pragma thumb reset
