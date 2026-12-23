// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

struct UnkNode_02063e34 {
    s32 height;
    UnkNode_02063e34 *left;
    UnkNode_02063e34 *right;
    UnkNode_02063e34 *parent;
    u32 key;
};

struct UnkTree_02063e34 {
    UnkNode_02063e34 *root;
};

typedef u32 UnkKey_02063e34;

struct UnkVBase_02063e34 {
    W20_VTABLE
};
struct UnkVOwner_02063e34 : UnkVBase_02063e34, UnkNode_02063e34 {
};

extern "C" UnkNode_02063e34 *UiObjectRegistry_FindNode(UnkTree_02063e34 *t, UnkKey_02063e34 *key);
extern "C" void UiObjectRegistry_Rebalance(UnkTree_02063e34 *t, UnkNode_02063e34 *n);

#pragma always_inline on
static inline UnkVOwner_02063e34 *Find_02063e34(UnkTree_02063e34 *t, UnkKey_02063e34 key) {
    UnkKey_02063e34 k = key;
    return static_cast<UnkVOwner_02063e34 *>(UiObjectRegistry_FindNode(t, &k));
}

static inline BOOL HasTwo_02063e34(UnkNode_02063e34 *n) {
    BOOL r = FALSE;
    if (n->left != NULL && n->right != NULL) {
        r = TRUE;
    }
    return r;
}

static inline UnkNode_02063e34 *Rightmost_02063e34(UnkNode_02063e34 *n) {
    UnkNode_02063e34 *r;
    while (n != NULL) {
        r = n->right;
        if (r == NULL) {
            break;
        }
        n = r;
    }
    return n;
}

extern "C" void UiObjectRegistry_Destroy(UnkTree_02063e34 *t, UnkKey_02063e34 key) {
    UnkVOwner_02063e34 *o;
    UnkNode_02063e34 *n;
    UnkNode_02063e34 **link;
    UnkKey_02063e34 k = key;
    o = static_cast<UnkVOwner_02063e34 *>(UiObjectRegistry_FindNode(t, &k));
    if (o != NULL) {
        o->v03();
        o->v00();
    }
    n = UiObjectRegistry_FindNode(t, &key);
    if (n == NULL) {
        return;
    }
    if (n->parent != NULL) {
        if (n->parent->left == n) {
            link = &n->parent->left;
        } else {
            link = &n->parent->right;
        }
    } else {
        if (t->root != n) {
            return;
        }
        link = &t->root;
    }
    if (HasTwo_02063e34(n)) {
        UnkNode_02063e34 *s = Rightmost_02063e34(n->left);
        if (s == n->left) {
            *link = s;
            s->parent = n->parent;
            s->right = n->right;
            if (s->right != NULL) {
                s->right->parent = s;
            }
            UiObjectRegistry_Rebalance(t, s);
        } else {
            UnkNode_02063e34 *sp = s->parent;
            sp->right = s->left;
            if (s->left != NULL) {
                s->left->parent = s->parent;
            }
            *link = s;
            s->parent = n->parent;
            s->left = n->left;
            if (s->left != NULL) {
                s->left->parent = s;
            }
            s->right = n->right;
            if (s->right != NULL) {
                s->right->parent = s;
            }
            UiObjectRegistry_Rebalance(t, sp);
        }
    } else if (n->left != NULL) {
        *link = n->left;
        n->left->parent = n->parent;
        UiObjectRegistry_Rebalance(t, n->parent);
    } else if (n->right != NULL) {
        *link = n->right;
        n->right->parent = n->parent;
        UiObjectRegistry_Rebalance(t, n->parent);
    } else {
        *link = 0;
        UiObjectRegistry_Rebalance(t, n->parent);
    }
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->height = 0;
}

#pragma thumb reset
