// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiHelp.h"
#include "engine/Graphics/Ui/UiMessageBox.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectDefList.h"
#include "engine/Graphics/Ui/UiParticles.h"
#include "engine/Graphics/Ui/UiPointer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Graphics/Ui/UiScissor.h"
#include "engine/Graphics/Ui/UiText.h"
#include "engine/Graphics/Ui/UiTexture.h"

typedef struct UnkDef_02063fe8 UnkDef_02063fe8;
typedef struct UnkSub_02063fe8 UnkSub_02063fe8;

struct UnkSub_02063fe8 {
    u8 pad0[0x1c];
    u32 f1c;
    u32 *f20;
};

struct UnkDef_02063fe8 {
    u32 f0;
    u32 type;
    UnkSub_02063fe8 *f8;
};

#pragma thumb on

void UiObjectRegistry_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
}

void UiObjectRegistry_dtor(void) {
}

#pragma thumb reset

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
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_Find : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_Find *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20VBase {
    W20_VTABLE
};
struct W20MapVOwner_UiObjectRegistry_Find : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_Find *W20Map_Find(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_Find *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" W20MapVOwner_UiObjectRegistry_Find *UiObjectRegistry_Find(UiObjectRegistry *m, u32 key) {
    return static_cast<W20MapVOwner_UiObjectRegistry_Find *>(UiObjectRegistry_FindNode(m, &key));
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_FindText : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_FindText(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_FindText *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_FindText : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_FindText *W20Map_Find_UiObjectRegistry_FindText(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_FindText *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" UnkStruct_02063c34 *UiObjectRegistry_FindText(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    UnkStruct_02063c34 *o = (UnkStruct_02063c34 *)W20Map_Owner_UiObjectRegistry_FindText(UiObjectRegistry_FindNode(m, &k));
    if (o != 0 && o->fd0->type == 0x54584554) {
        return o;
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_FindTexture : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_FindTexture(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_FindTexture *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_FindTexture : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_FindTexture *W20Map_Find_UiObjectRegistry_FindTexture(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_FindTexture *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" UnkStruct_02063c60 *UiObjectRegistry_FindTexture(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    UnkStruct_02063c60 *o = (UnkStruct_02063c60 *)W20Map_Owner_UiObjectRegistry_FindTexture(UiObjectRegistry_FindNode(m, &k));
    if (o != 0 && o->fd0->type == 0x52545854) {
        return o;
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

struct UnkVBase_02063c8c {
    W20_VTABLE
};
struct UnkObj_02063c8c : UnkVBase_02063c8c, UiMapNode {
    u8 pad18[0xce - 0x18];
    u8 bits : 6;
    u8 mode : 2;
};

#pragma always_inline on
static inline UiObjectDef *Lookup_02063c8c(u8 *data, u32 id) {
    UiObjectDef *r = UiObjectDefList_FindDef((UiObjectDefBlock *)(data + 0x2b4), id);
    return r;
}

static inline void Insert_02063c8c(UiObjectRegistry *t, UiMapNode *n) {
    UiMapNode *cur;
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->height = 0;
    cur = t->root;
    if (cur == NULL) {
        t->root = n;
        return;
    }
    while (cur != NULL) {
        if (((!(cur->key < n->key) && !(n->key < cur->key)) ? TRUE : FALSE)) {
            return;
        }
        if (cur->key < n->key) {
            if (cur->right != NULL) {
                cur = cur->right;
            } else {
                cur->right = n;
                n->parent = cur;
                break;
            }
        } else {
            if (cur->left != NULL) {
                cur = cur->left;
            } else {
                cur->left = n;
                n->parent = cur;
                break;
            }
        }
    }
    UiObjectRegistry_Rebalance(t, cur);
}

static inline UnkObj_02063c8c *Find_02063c8c(UiObjectRegistry *t, u32 key) {
    u32 k = key;
    return static_cast<UnkObj_02063c8c *>(UiObjectRegistry_FindNode(t, &k));
}

extern "C" void UiObjectRegistry_Create(UiObjectRegistry *m, u32 id, u8 *data, u8 mode) {
    UnkObj_02063c8c *obj;
    UiObjectDef *res;
    if (m->createPtr == NULL) {
        return;
    }
    gUiCreateScreen = mode;
    res = Lookup_02063c8c(data, id);
    if (res == NULL) {
        return;
    }
    obj = 0;
    if (res->type == 0x504f5247) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiGroup_ctor)(p, res) : p;
        m->createPtr += 0x158;
    } else if (res->type == 0x54584554) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiText_ctor)(p, res) : p;
        m->createPtr += 0x3cc;
    } else if (res->type == 0x52545854) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiTexture_ctor)(p, res) : p;
        m->createPtr += 0x194;
    } else if (res->type == 0x53494353) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiScissor_ctor)(p, res) : p;
        m->createPtr += 0x120;
    } else if (res->type == 0x4247534d) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiMessageBox_ctor)(p, res) : p;
        m->createPtr += 0x120;
    } else if (res->type == 0x54524150) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiParticles_ctor)(p, res) : p;
        m->createPtr += 0x18c;
    } else if (res->type == 0x44524f47) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiGouraudRect_ctor)(p, res) : p;
        m->createPtr += 0x158;
    } else if (res->type == 0x504c4548) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiHelp_ctor)(p, res) : p;
        m->createPtr += 0x120;
    } else if (res->type == 0x43524e47) {
    } else if (res->type == 0x52544e50) {
        UnkObj_02063c8c *p = (UnkObj_02063c8c *)m->createPtr;
        obj = p != NULL ? ((UnkObj_02063c8c * (*)(void *, UiObjectDef *))UiPointer_ctor)(p, res) : p;
        m->createPtr += 0x160;
    }
    if (obj == NULL) {
        return;
    }
    obj->key = id;
    Insert_02063c8c(m, obj);
    UnkObj_02063c8c *o = Find_02063c8c(m, id);
    if (o != NULL) {
        o->mode = mode;
        o->v02();
    }
}

#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

struct UnkVBase_02063e34 {
    W20_VTABLE
};
struct UnkVOwner_02063e34 : UnkVBase_02063e34, UiMapNode {
};

#pragma always_inline on
static inline UnkVOwner_02063e34 *Find_02063e34(UiObjectRegistry *t, UnkKey_02063e34 key) {
    UnkKey_02063e34 k = key;
    return static_cast<UnkVOwner_02063e34 *>(UiObjectRegistry_FindNode(t, &k));
}

static inline BOOL HasTwo_02063e34(UiMapNode *n) {
    BOOL r = FALSE;
    if (n->left != NULL && n->right != NULL) {
        r = TRUE;
    }
    return r;
}

static inline UiMapNode *Rightmost_02063e34(UiMapNode *n) {
    UiMapNode *r;
    while (n != NULL) {
        r = n->right;
        if (r == NULL) {
            break;
        }
        n = r;
    }
    return n;
}

extern "C" void UiObjectRegistry_Destroy(UiObjectRegistry *t, UnkKey_02063e34 key) {
    UnkVOwner_02063e34 *o;
    UiMapNode *n;
    UiMapNode **link;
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
        UiMapNode *s = Rightmost_02063e34(n->left);
        if (s == n->left) {
            *link = s;
            s->parent = n->parent;
            s->right = n->right;
            if (s->right != NULL) {
                s->right->parent = s;
            }
            UiObjectRegistry_Rebalance(t, s);
        } else {
            UiMapNode *sp = s->parent;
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
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_PlayAnimTo : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_PlayAnimTo(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_PlayAnimTo *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_PlayAnimTo : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_PlayAnimTo *W20Map_Find_UiObjectRegistry_PlayAnimTo(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_PlayAnimTo *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" s32 UiObjectRegistry_PlayAnimTo(UiObjectRegistry *m, u32 key, s32 a, s32 b) {
    W20MapVOwner_UiObjectRegistry_PlayAnimTo *o = W20Map_Find_UiObjectRegistry_PlayAnimTo(m, key);
    if (o != 0) {
        return o->v06(a, b);
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_PlayAnim : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_PlayAnim(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_PlayAnim *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_PlayAnim : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_PlayAnim *W20Map_Find_UiObjectRegistry_PlayAnim(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_PlayAnim *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" s32 UiObjectRegistry_PlayAnim(UiObjectRegistry *m, u32 key, s32 a, s32 b, s32 c, u8 d, s32 e, u8 f) {
    W20MapVOwner_UiObjectRegistry_PlayAnim *o = W20Map_Find_UiObjectRegistry_PlayAnim(m, key);
    if (o != 0) {
        return o->v05(a, b, c, d, e, f);
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_PauseAnim : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_PauseAnim(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_PauseAnim *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_PauseAnim : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_PauseAnim *W20Map_Find_UiObjectRegistry_PauseAnim(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_PauseAnim *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" void UiObjectRegistry_PauseAnim(UiObjectRegistry *m, u32 key) {
    W20MapVOwner_UiObjectRegistry_PauseAnim *o = W20Map_Find_UiObjectRegistry_PauseAnim(m, key);
    if (o != 0) {
        o->v10();
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_ResumeAnim : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_ResumeAnim(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_ResumeAnim *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_ResumeAnim : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_ResumeAnim *W20Map_Find_UiObjectRegistry_ResumeAnim(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_ResumeAnim *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" void UiObjectRegistry_ResumeAnim(UiObjectRegistry *m, u32 key) {
    W20MapVOwner_UiObjectRegistry_ResumeAnim *o = W20Map_Find_UiObjectRegistry_ResumeAnim(m, key);
    if (o != 0) {
        o->v11();
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_IsAnimFinished : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_IsAnimFinished(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_IsAnimFinished *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_IsAnimFinished : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_IsAnimFinished *W20Map_Find_UiObjectRegistry_IsAnimFinished(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_IsAnimFinished *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" BOOL UiObjectRegistry_IsAnimFinished(UiObjectRegistry *m, u32 key) {
    W20MapVOwner_UiObjectRegistry_IsAnimFinished *o = W20Map_Find_UiObjectRegistry_IsAnimFinished(m, key);
    if (o != 0) {
        return UiObject_IsAnimFinished((s32)o);
    }
    return TRUE;
}

extern "C" u32 UiObjectRegistry_GetObjectSize(void *a, u32 key, u8 *res) {
    u32 total;
    u32 i;
    UnkDef_02063fe8 *d;
    i = 0;
    total = 0;
    d = (UnkDef_02063fe8 *)UiObjectDefList_FindDef((UiObjectDefBlock *)(res + 0x2b4), key);
    if (d != NULL) {
        if (d->type == 0x504f5247) {
            UnkSub_02063fe8 *s;
            total += 0x158;
            s = d->f8;
            for (; i < s->f1c; i++) {
                total += UiObjectRegistry_GetObjectSize(a, s->f20[i], res);
            }
        }
        if (d->type == 0x52545854) {
            total += 0x194;
        }
        if (d->type == 0x54584554) {
            total += 0x3cc;
        }
        if (d->type == 0x53494353) {
            total += 0x120;
        }
        if (d->type == 0x4247534d) {
            total += 0x120;
        }
        if (d->type == 0x54524150) {
            total += 0x18c;
        }
        if (d->type == 0x44524f47) {
            total += 0x158;
        }
        if (d->type == 0x504c4548) {
            total += 0x120;
        }
        if (d->type == 0x52544e50) {
            total += 0x160;
        }
    }
    return total;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_SetAnimProgress : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_SetAnimProgress(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_SetAnimProgress *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_SetAnimProgress : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_SetAnimProgress *W20Map_Find_UiObjectRegistry_SetAnimProgress(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_SetAnimProgress *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" s32 UiObjectRegistry_SetAnimProgress(UiObjectRegistry *m, u32 key, s32 a, s32 b, float t) {
    W20MapVOwner_UiObjectRegistry_SetAnimProgress *o = W20Map_Find_UiObjectRegistry_SetAnimProgress(m, key);
    if (o != 0) {
        /* slot 7: not o->v07(), a float would be promoted to double by (...) */
        return ((BOOL (*)(void *, u32, u32, float))(*(u32 **)o)[7])(o, a, b, t);
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_SetAnimOverrides : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_SetAnimOverrides(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_SetAnimOverrides *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_SetAnimOverrides : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_SetAnimOverrides *W20Map_Find_UiObjectRegistry_SetAnimOverrides(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_SetAnimOverrides *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" BOOL UiObjectRegistry_SetAnimOverrides(UiObjectRegistry *m, u32 key, s32 a) {
    W20MapVOwner_UiObjectRegistry_SetAnimOverrides *o = W20Map_Find_UiObjectRegistry_SetAnimOverrides(m, key);
    if (o != 0) {
        o->v35(a);
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiObjectRegistry_FindPointer : W20MapBase0, UiMapNode {
};

static inline void *W20Map_Owner_UiObjectRegistry_FindPointer(UiMapNode *n) {
    return static_cast<W20MapOwner_UiObjectRegistry_FindPointer *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiObjectRegistry_FindPointer : W20VBase, UiMapNode {
};

static inline W20MapVOwner_UiObjectRegistry_FindPointer *W20Map_Find_UiObjectRegistry_FindPointer(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiObjectRegistry_FindPointer *>(UiObjectRegistry_FindNode(m, &k));
}

extern "C" UnkStruct_0206410c *UiObjectRegistry_FindPointer(UiObjectRegistry *m, u32 key) {
    u32 k = key;
    UnkStruct_0206410c *o = (UnkStruct_0206410c *)W20Map_Owner_UiObjectRegistry_FindPointer(UiObjectRegistry_FindNode(m, &k));
    if (o != 0 && o->fd0->type == 0x52544e50) {
        return o;
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" UiMapNode *UiObjectRegistry_FindNode(UiObjectRegistry *t, const u32 *key) {
    UiMapNode *n = t->root;
    while (n != 0) {
        BOOL eq;
        u32 a = n->key;
        u32 b = *key;
        eq = FALSE;
        if (!(a < b) && !(b < a)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (a < b) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

#pragma always_inline on
static inline UiMapNode *RotLL_02064168(UiObjectRegistry *t, UiMapNode **link) {
    UiMapNode *x = *link;
    UiMapNode *n = x->left;
    UiMapNode *b = n->right;
    *link = n;
    n->parent = x->parent;
    n->right = x;
    x->parent = n;
    x->left = b;
    if (b != NULL) {
        b->parent = x;
    }
    UiObjectRegistry_UpdateNodeHeight(t, x);
    UiObjectRegistry_UpdateNodeHeight(t, n);
    return n;
}

static inline UiMapNode *RotRR_02064168(UiObjectRegistry *t, UiMapNode **link) {
    UiMapNode *x = *link;
    UiMapNode *n = x->right;
    UiMapNode *b = n->left;
    *link = n;
    n->parent = x->parent;
    n->left = x;
    x->parent = n;
    x->right = b;
    if (b != NULL) {
        b->parent = x;
    }
    UiObjectRegistry_UpdateNodeHeight(t, x);
    UiObjectRegistry_UpdateNodeHeight(t, n);
    return n;
}

static inline UiMapNode *RotLR_02064168(UiObjectRegistry *t, UiMapNode **link) {
    UiMapNode *x = *link;
    UiMapNode *y = x->left;
    UiMapNode *n = y->right;
    UiMapNode *b = n->left;
    UiMapNode *c = n->right;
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
    UiObjectRegistry_UpdateNodeHeight(t, y);
    UiObjectRegistry_UpdateNodeHeight(t, x);
    UiObjectRegistry_UpdateNodeHeight(t, n);
    return n;
}

static inline UiMapNode *RotRL_02064168(UiObjectRegistry *t, UiMapNode **link) {
    UiMapNode *x = *link;
    UiMapNode *y = x->right;
    UiMapNode *n = y->left;
    UiMapNode *b = n->left;
    UiMapNode *c = n->right;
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
    UiObjectRegistry_UpdateNodeHeight(t, x);
    UiObjectRegistry_UpdateNodeHeight(t, y);
    UiObjectRegistry_UpdateNodeHeight(t, n);
    return n;
}

extern "C" void UiObjectRegistry_Rebalance(UiObjectRegistry *t, UiMapNode *n) {
    UiMapNode **link;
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
        bal = UiObjectRegistry_GetNodeBalance(t, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (UiObjectRegistry_GetNodeBalance(t, n->left) >= 0) {
                        n = RotLL_02064168(t, link);
                    } else {
                        n = RotLR_02064168(t, link);
                    }
                } else {
                    if (UiObjectRegistry_GetNodeBalance(t, n->right) <= 0) {
                        n = RotRR_02064168(t, link);
                    } else {
                        n = RotRL_02064168(t, link);
                    }
                }
                bal = UiObjectRegistry_GetNodeBalance(t, n);
            }
        }
        n = n->parent;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" s32 UiObjectRegistry_GetNodeBalance(void *t, UiMapNode *n) {
    UiMapNode *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UiMapNode *r = n->right;
    if (l != 0) {
        hl = l->height + 1;
    }
    if (r != 0) {
        hr = r->height + 1;
    }
    if (hl > hr) {
        n->height = hl;
    } else {
        n->height = hr;
    }
    return hl - hr;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiObjectRegistry_UpdateNodeHeight(void *t, UiMapNode *n) {
    UiMapNode *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UiMapNode *r = n->right;
    if (l != 0) {
        hl = l->height + 1;
    }
    if (r != 0) {
        hr = r->height + 1;
    }
    if (hl > hr) {
        n->height = hl;
    } else {
        n->height = hr;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

