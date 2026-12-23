// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_02064f34 {
    s32 height;
    UnkNode_02064f34 *left;
    UnkNode_02064f34 *right;
    UnkNode_02064f34 *parent;
    u32 key;
};

struct UnkTree_02064f34 {
    UnkNode_02064f34 *root;
};

extern "C" s32 UiSceneManager_GetNodeBalance(UnkTree_02064f34 *t, UnkNode_02064f34 *n);
extern "C" void UiSceneManager_UpdateNodeHeight(UnkTree_02064f34 *t, UnkNode_02064f34 *n);

#pragma always_inline on
static inline UnkNode_02064f34 *RotLL_02064f34(UnkTree_02064f34 *t, UnkNode_02064f34 **link) {
    UnkNode_02064f34 *x = *link;
    UnkNode_02064f34 *n = x->left;
    UnkNode_02064f34 *b = n->right;
    *link = n;
    n->parent = x->parent;
    n->right = x;
    x->parent = n;
    x->left = b;
    if (b != NULL) {
        b->parent = x;
    }
    UiSceneManager_UpdateNodeHeight(t, x);
    UiSceneManager_UpdateNodeHeight(t, n);
    return n;
}

static inline UnkNode_02064f34 *RotRR_02064f34(UnkTree_02064f34 *t, UnkNode_02064f34 **link) {
    UnkNode_02064f34 *x = *link;
    UnkNode_02064f34 *n = x->right;
    UnkNode_02064f34 *b = n->left;
    *link = n;
    n->parent = x->parent;
    n->left = x;
    x->parent = n;
    x->right = b;
    if (b != NULL) {
        b->parent = x;
    }
    UiSceneManager_UpdateNodeHeight(t, x);
    UiSceneManager_UpdateNodeHeight(t, n);
    return n;
}

static inline UnkNode_02064f34 *RotLR_02064f34(UnkTree_02064f34 *t, UnkNode_02064f34 **link) {
    UnkNode_02064f34 *x = *link;
    UnkNode_02064f34 *y = x->left;
    UnkNode_02064f34 *n = y->right;
    UnkNode_02064f34 *b = n->left;
    UnkNode_02064f34 *c = n->right;
    *link = n;
    n->parent = x->parent;
    n->left = y;
    y->parent = n;
    n->right = x;
    x->parent = n;
    y->right = b;
    if (b != NULL) {
        b->parent = y;
    }
    x->left = c;
    if (c != NULL) {
        c->parent = x;
    }
    UiSceneManager_UpdateNodeHeight(t, y);
    UiSceneManager_UpdateNodeHeight(t, x);
    UiSceneManager_UpdateNodeHeight(t, n);
    return n;
}

static inline UnkNode_02064f34 *RotRL_02064f34(UnkTree_02064f34 *t, UnkNode_02064f34 **link) {
    UnkNode_02064f34 *x = *link;
    UnkNode_02064f34 *y = x->right;
    UnkNode_02064f34 *n = y->left;
    UnkNode_02064f34 *b = n->left;
    UnkNode_02064f34 *c = n->right;
    *link = n;
    n->parent = x->parent;
    n->left = x;
    x->parent = n;
    n->right = y;
    y->parent = n;
    x->right = b;
    if (b != NULL) {
        b->parent = x;
    }
    y->left = c;
    if (c != NULL) {
        c->parent = y;
    }
    UiSceneManager_UpdateNodeHeight(t, x);
    UiSceneManager_UpdateNodeHeight(t, y);
    UiSceneManager_UpdateNodeHeight(t, n);
    return n;
}

extern "C" void UiSceneManager_Rebalance(UnkTree_02064f34 *t, UnkNode_02064f34 *n) {
    UnkNode_02064f34 **link;
    s32 bal;
    while (n != NULL) {
        if (n->parent != NULL) {
            if (n->parent->left == n) {
                link = &n->parent->left;
            } else {
                link = &n->parent->right;
            }
        } else {
            link = &t->root;
        }
        bal = UiSceneManager_GetNodeBalance(t, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (UiSceneManager_GetNodeBalance(t, n->left) >= 0) {
                        n = RotLL_02064f34(t, link);
                    } else {
                        n = RotLR_02064f34(t, link);
                    }
                } else {
                    if (UiSceneManager_GetNodeBalance(t, n->right) <= 0) {
                        n = RotRR_02064f34(t, link);
                    } else {
                        n = RotRL_02064f34(t, link);
                    }
                }
                bal = UiSceneManager_GetNodeBalance(t, n);
            }
        }
        n = n->parent;
    }
}

#pragma thumb reset
