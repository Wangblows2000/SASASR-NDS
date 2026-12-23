// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Memory/Heap.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/MSL/common/printf.h"
#include "libs/Runtime/nitro/clear.h"

typedef struct UnkHandler_02065868 UnkHandler_02065868;
typedef struct UnkIter_02065868 UnkIter_02065868;
typedef struct UnkMap_02065868 UnkMap_02065868;

struct UnkHandler_02065868 {
    void *vt;
};

struct UnkIter_02065868 {
    void *node;
};

struct UnkMap_02065868 {
    u32 f0;
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma optimize_for_size on
#pragma thumb on

#pragma always_inline on
static inline void Reg_02065868(UnkMap_02065868 *m, u32 key, void *vt) {
    UnkIter_02065868 it;
    UnkIter_02065868 end;
    u32 k = key;
    Heap_Push(0);
    UiResourceHandlerMap_FindForRegister((UiResourceHandlerMap *)&it, (UnkMap_02065a40 *)m, &k);
    UiResourceHandlerMap_EndForRegister((u8 *)&end, (s32)m);
    if (it.node == end.node) {
        UnkHandler_02065868 *h = (UnkHandler_02065868 *)_Znwm(4);
        if (h != 0) {
            h->vt = vt;
        }
        *UiResourceHandlerMap_GetOrInsert((UnkMap_02065a78 *)&(*(UnkMap_02065868 *)gUiResourceHandlers), &k) = h;
    }
    Heap_Pop();
}

extern "C" void UiPackageManager_RegisterHandlers(u8 *done) {
    UnkMap_02065868 *m = &(*(UnkMap_02065868 *)gUiResourceHandlers);
    if (*done != 0) {
        return;
    }
    Heap_Push(0);
    Reg_02065868(m, 0x4d52464b, UiKeyframeHandler_vtable);
    Reg_02065868(m, 0x454e4353, UiSceneHandler_vtable);
    Reg_02065868(m, 0x534a424f, UiObjectDefHandler_vtable);
    Reg_02065868(m, 0x544e4f46, UiFontHandler_vtable);
    Reg_02065868(m, 0x54584554, UiStringHandler_vtable);
    Reg_02065868(m, 0x58455450, UiTextureHandler_vtable);
    Heap_Pop();
    *done = 1;
}

#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};

#pragma thumb on

extern "C" void UiResourceHandlerMap_FindForRegister(UiResourceHandlerMap *out, UnkMap_02065a40 *m, const u32 *key) {
    UnkNode_02065a40 *y = &m->header;
    UnkNode_02065a40 *x = m->header.left;
    while (x != 0) {
        if (!(x->key < *key)) {
            y = x;
            x = x->left;
        } else {
            x = x->right;
        }
    }
    if (y == &m->header || *key < y->key) {
        y = &m->header;
    }
    out->count = (u32)y;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiResourceHandlerMap_EndForRegister(u8 *p0, s32 p1) {
    *(u32 *)p0 = (u32)((u8 *)p1 + 0x4);
}

#pragma thumb reset

#pragma optimize_for_size on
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

inline void *operator new(__SIZE_TYPE__, void *p) {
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
    UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)x, TRUE);
    while (Cont(x, root.p)) {
        UnkNode_02065a78 *p = Parent(x);
        UnkNode_02065a78 *g = Parent(p);
        UnkNode_02065a78 *y;
        if (p == g->left) {
            y = g->right;
            if (y != 0 && IsRed(y) == 1) {
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)p, FALSE);
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)y, FALSE);
                x = Parent(Parent(x));
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)x, TRUE);
            } else {
                if (x == p->right) {
                    x = p;
                    UiResourceHandlerMap_RotateLeft((u8 *)x, (u8 *)&root.p);
                }
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)Parent(x), FALSE);
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)Parent(Parent(x)), TRUE);
                UiResourceHandlerMap_RotateRight((u8 *)Parent(Parent(x)), (u8 *)&root.p);
            }
        } else {
            y = g->left;
            if (y != 0 && IsRed(y) == 1) {
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)p, FALSE);
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)y, FALSE);
                x = Parent(Parent(x));
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)x, TRUE);
            } else {
                if (x == p->left) {
                    x = p;
                    UiResourceHandlerMap_RotateRight((u8 *)x, (u8 *)&root.p);
                }
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)Parent(x), FALSE);
                UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)Parent(Parent(x)), TRUE);
                UiResourceHandlerMap_RotateLeft((u8 *)Parent(Parent(x)), (u8 *)&root.p);
            }
        }
    }
    UiResourceHandlerMap_SetNodeColor((UiResourceHandlerMap *)root.p, FALSE);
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
    UiResourceHandlerMap_NodeHolder_dtor((u8 *)&h);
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
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiResourceHandlerMap_NodeHolder_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        _ZdlPv((void *)t0);
    }
    return (s32)p0;
}

void UiPackageManager_ctor(u8 *p0) {
    *(u8 *)p0 = 0;
}

#pragma thumb reset

