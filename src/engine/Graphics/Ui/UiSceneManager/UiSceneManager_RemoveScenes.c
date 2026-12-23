// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_020648f8 {
    s32 height;
    UnkNode_020648f8 *left;
    UnkNode_020648f8 *right;
    UnkNode_020648f8 *parent;
    u32 key;
};

struct UnkTree_020648f8 {
    UnkNode_020648f8 *root;
};

struct UnkEnt_020648f8 {
    u32 key;
    u8 pad4[0x14];
};

struct UnkList_020648f8 {
    u32 count;
    UnkEnt_020648f8 ents[1];
};

extern "C" UnkNode_020648f8 *UiSceneManager_FindScene(UnkTree_020648f8 *t, u32 *key);
extern "C" void UiSceneManager_Rebalance(UnkTree_020648f8 *t, UnkNode_020648f8 *n);
extern "C" void UiScene_DestroyObjects(UnkNode_020648f8 *n);
extern "C" void UiScene_dtor(UnkNode_020648f8 *n);
extern "C" void _ZdlPv(void *p);

#pragma always_inline on
static inline UnkNode_020648f8 *Find_020648f8(UnkTree_020648f8 *t, u32 key) {
    u32 k = key;
    return UiSceneManager_FindScene(t, &k);
}

static inline BOOL HasTwo_020648f8(UnkNode_020648f8 *n) {
    BOOL r = FALSE;
    if (n->left != NULL && n->right != NULL) {
        r = TRUE;
    }
    return r;
}

static inline UnkNode_020648f8 *Rightmost_020648f8(UnkNode_020648f8 *n) {
    UnkNode_020648f8 *r;
    while (n != NULL) {
        r = n->right;
        if (r == NULL) {
            break;
        }
        n = r;
    }
    return n;
}

static inline void Remove_020648f8(UnkTree_020648f8 *t, UnkNode_020648f8 *n) {
    UnkNode_020648f8 **link;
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
    if (HasTwo_020648f8(n)) {
        UnkNode_020648f8 *s = n->left;
        UnkNode_020648f8 *r;
        while (s != NULL) {
            r = s->right;
            if (r == NULL) {
                break;
            }
            s = r;
        }
        if (s == n->left) {
            *link = s;
            s->parent = n->parent;
            s->right = n->right;
            if (s->right != NULL) {
                s->right->parent = s;
            }
            UiSceneManager_Rebalance(t, s);
        } else {
            UnkNode_020648f8 *sp = s->parent;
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
            UiSceneManager_Rebalance(t, sp);
        }
    } else if (n->left != NULL) {
        *link = n->left;
        n->left->parent = n->parent;
        UiSceneManager_Rebalance(t, n->parent);
    } else if (n->right != NULL) {
        *link = n->right;
        n->right->parent = n->parent;
        UiSceneManager_Rebalance(t, n->parent);
    } else {
        *link = 0;
        UiSceneManager_Rebalance(t, n->parent);
    }
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->height = 0;
}

extern "C" void UiSceneManager_RemoveScenes(UnkTree_020648f8 *t, UnkEnt_020648f8 *e) {
    u32 i;
    u32 count = *(u32 *)e;
    e = (UnkEnt_020648f8 *)((u32 *)e + 1);
    for (i = 0; i < count; e++, i++) {
        u32 k = e->key;
        UnkNode_020648f8 *n = UiSceneManager_FindScene(t, &k);
        UnkNode_020648f8 *m = Find_020648f8(t, k);
        if (m != NULL) {
            UiScene_DestroyObjects(m);
        }
        Remove_020648f8(t, n);
        if (n != NULL) {
            if (n != NULL) {
                UiScene_dtor(n);
                _ZdlPv(n);
            }
        }
    }
}

#pragma thumb reset
