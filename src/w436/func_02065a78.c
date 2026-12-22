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
extern void *data_0210acac;
extern char data_0210ace4[];
extern char data_0210acb0[];
s32 func_020e2938(const char *fmt, ...);
void func_020e0640(void);
void *func_02038328(u32 size);
void *func_020e9594(void *p, u32 n);
void func_020652e8(UnkNode_02065a78 *n, BOOL red);
void func_02065250(UnkNode_02065a78 *n, UnkNode_02065a78 **root);
void func_0206529c(UnkNode_02065a78 *n, UnkNode_02065a78 **root);
UnkHold_02065a78 *func_02065cac(UnkHold_02065a78 *h);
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
    func_020652e8(x, TRUE);
    while (Cont(x, root.p)) {
        UnkNode_02065a78 *p = Parent(x);
        UnkNode_02065a78 *g = Parent(p);
        UnkNode_02065a78 *y;
        if (p == g->left) {
            y = g->right;
            if (y != 0 && IsRed(y) == 1) {
                func_020652e8(p, FALSE);
                func_020652e8(y, FALSE);
                x = Parent(Parent(x));
                func_020652e8(x, TRUE);
            } else {
                if (x == p->right) {
                    x = p;
                    func_02065250(x, &root.p);
                }
                func_020652e8(Parent(x), FALSE);
                func_020652e8(Parent(Parent(x)), TRUE);
                func_0206529c(Parent(Parent(x)), &root.p);
            }
        } else {
            y = g->left;
            if (y != 0 && IsRed(y) == 1) {
                func_020652e8(p, FALSE);
                func_020652e8(y, FALSE);
                x = Parent(Parent(x));
                func_020652e8(x, TRUE);
            } else {
                if (x == p->left) {
                    x = p;
                    func_0206529c(x, &root.p);
                }
                func_020652e8(Parent(x), FALSE);
                func_020652e8(Parent(Parent(x)), TRUE);
                func_02065250(Parent(Parent(x)), &root.p);
            }
        }
    }
    func_020652e8(root.p, FALSE);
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
        func_020e2938(data_0210ace4);
        func_020e0640();
    }
    nn = (UnkNode_02065a78 *)func_02038328(sizeof(UnkNode_02065a78));
    if (nn == 0) {
        func_020e2938(data_0210acb0);
        func_020e0640();
    }
    func_020e9594(&al, 1);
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
    func_02065cac(&h);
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
        UnkNode_02065a78 *r = Insert(m, pos, left, first, UnkPair_02065a78(*key, data_0210acac));
        return *(UnkPair_02065a78 *)&r->key;
    }
    return *(UnkPair_02065a78 *)&lb->key;
}

extern "C" void **func_02065a78(UnkMap_02065a78 *m, const u32 *key) {
    return &FindOrInsert(m, key).val;
}

#pragma thumb reset
