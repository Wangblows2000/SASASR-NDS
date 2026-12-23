// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_02065a78 {
    UnkNode_02065a78 *left;
    UnkNode_02065a78 *right;
    u32 parent;
    u32 key;
    void *val;
};

struct UnkPair_02065a78 {
    u32 key;
    void *val;
    UnkPair_02065a78(u32 k, void *v) : key(k), val(v) {}
    UnkPair_02065a78(const UnkPair_02065a78 &o) : key(o.key), val(o.val) {}
};

inline void *operator new(unsigned long, void *p) {
    return p;
}

struct UnkMap_02065a78 {
    u32 size;
    UnkNode_02065a78 *root;
    UnkNode_02065a78 *leftmost;
};

struct UnkAlloc_02065a78 {
    u8 b;
};

struct UnkHold_02065a78 {
    UnkNode_02065a78 **alloc;
    UnkNode_02065a78 *node;
};

extern "C" {
extern void *kNullUiResourceHandler;
extern char data_0210ace4[];
extern char data_0210acb0[];
s32 printf(const char *fmt, ...);
void abort(void);
void *_Znwm(u32 size);
void *__clear(void *p, u32 n);
void UiResourceHandlerMap_SetNodeColor(UnkNode_02065a78 *n, BOOL red);
void UiResourceHandlerMap_RotateLeft(UnkNode_02065a78 *n, UnkNode_02065a78 **root);
void UiResourceHandlerMap_RotateRight(UnkNode_02065a78 *n, UnkNode_02065a78 **root);
UnkHold_02065a78 *UiResourceHandlerMap_NodeHolder_dtor(UnkHold_02065a78 *h);
}

#pragma always_inline on
static inline UnkNode_02065a78 *Parent(UnkNode_02065a78 *n) {
    u32 mask = 1;
    return (UnkNode_02065a78 *)(n->parent & ~mask);
}

static inline BOOL IsRed(UnkNode_02065a78 *n) {
    return (BOOL)((n->parent & 1) ? 1 : 0);
}

static inline BOOL Cont(UnkNode_02065a78 *x, UnkNode_02065a78 *root) {
    BOOL c = FALSE;
    if (x != root && IsRed(Parent(x)) == 1) {
        c = TRUE;
    }
    return c;
}

struct UnkRoot_02065a78 {
    UnkNode_02065a78 *p;
};

static inline void Rebalance(UnkRoot_02065a78 &root, UnkMap_02065a78 *m, UnkNode_02065a78 *x) {
    root.p = m->root;
    UiResourceHandlerMap_SetNodeColor(x, TRUE);
    while (Cont(x, root.p)) {
        UnkNode_02065a78 *p = Parent(x);
        UnkNode_02065a78 *g = Parent(p);
        UnkNode_02065a78 *y;
        if (p == g->left) {
            y = g->right;
            if (y != 0 && IsRed(y) == 1) {
                UiResourceHandlerMap_SetNodeColor(p, FALSE);
                UiResourceHandlerMap_SetNodeColor(y, FALSE);
                x = Parent(Parent(x));
                UiResourceHandlerMap_SetNodeColor(x, TRUE);
            } else {
                if (x == p->right) {
                    x = p;
                    UiResourceHandlerMap_RotateLeft(x, &root.p);
                }
                UiResourceHandlerMap_SetNodeColor(Parent(x), FALSE);
                UiResourceHandlerMap_SetNodeColor(Parent(Parent(x)), TRUE);
                UiResourceHandlerMap_RotateRight(Parent(Parent(x)), &root.p);
            }
        } else {
            y = g->left;
            if (y != 0 && IsRed(y) == 1) {
                UiResourceHandlerMap_SetNodeColor(p, FALSE);
                UiResourceHandlerMap_SetNodeColor(y, FALSE);
                x = Parent(Parent(x));
                UiResourceHandlerMap_SetNodeColor(x, TRUE);
            } else {
                if (x == p->left) {
                    x = p;
                    UiResourceHandlerMap_RotateRight(x, &root.p);
                }
                UiResourceHandlerMap_SetNodeColor(Parent(x), FALSE);
                UiResourceHandlerMap_SetNodeColor(Parent(Parent(x)), TRUE);
                UiResourceHandlerMap_RotateLeft(Parent(Parent(x)), &root.p);
            }
        }
    }
    UiResourceHandlerMap_SetNodeColor(root.p, FALSE);
}

static inline void Touch2(u32 *p, u32 *q) {
    *p = 0;
    *q = 0;
}

static inline UnkNode_02065a78 *NewNode(UnkMap_02065a78 *m, UnkNode_02065a78 *pos, bool left, bool first, UnkPair_02065a78 v, UnkRoot_02065a78 &rt) {
    UnkAlloc_02065a78 al;
    UnkHold_02065a78 h;
    int d0;
    int d1;
    Touch2((u32 *)&d0, (u32 *)&d1);
    UnkNode_02065a78 *nn;
    if (m->size == (u32)-1) {
        printf(data_0210ace4);
        abort();
    }
    nn = (UnkNode_02065a78 *)_Znwm(sizeof(UnkNode_02065a78));
    if (nn == 0) {
        printf(data_0210acb0);
        abort();
    }
    __clear(&al, 1);
    h.node = nn;
    h.alloc = &m->root;
    {
        new (&nn->key) UnkPair_02065a78(v);
    }
    nn = h.node;
    h.node = 0;
    nn->right = 0;
    nn->left = 0;
    {
        u32 *pp = &nn->parent;
        if (pp != 0) {
            *pp = (u32)pos;
        }
    }
    if (left) {
        pos->left = nn;
    } else {
        pos->right = nn;
    }
    m->size++;
    Rebalance(rt, m, nn);
    if (first) {
        m->leftmost = nn;
    }
    UiResourceHandlerMap_NodeHolder_dtor(&h);
    return nn;
}

static inline UnkNode_02065a78 *Insert(UnkMap_02065a78 *m, UnkNode_02065a78 *pos, bool left, bool first, const UnkPair_02065a78 &v) {
    UnkRoot_02065a78 root;
    return NewNode(m, pos, left, first, v, root);
}

static inline UnkPair_02065a78 &FindOrInsert(UnkMap_02065a78 *m, const u32 *key) {
    bool first;
    UnkNode_02065a78 *n = m->root;
    bool left = TRUE;
    UnkNode_02065a78 *lb = 0;
    UnkNode_02065a78 *pos = (UnkNode_02065a78 *)&m->root;
    first = TRUE;

    while (n != 0) {
        pos = n;
        if (*key < n->key) {
            n = n->left;
            left = TRUE;
        } else {
            lb = n;
            n = n->right;
            left = FALSE;
            first = FALSE;
        }
    }
    if (lb == 0 || lb->key < *key) {
        UnkNode_02065a78 *r = Insert(m, pos, left, first, UnkPair_02065a78(*key, kNullUiResourceHandler));
        return *(UnkPair_02065a78 *)&r->key;
    }
    return *(UnkPair_02065a78 *)&lb->key;
}

extern "C" void **UiResourceHandlerMap_GetOrInsert(UnkMap_02065a78 *m, const u32 *key) {
    return &FindOrInsert(m, key).val;
}

#pragma thumb reset
