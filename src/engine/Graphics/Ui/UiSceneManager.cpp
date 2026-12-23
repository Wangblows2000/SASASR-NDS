// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiPointer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/UiScene.h"
#include "engine/Graphics/Ui/UiText.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Graphics/Ui/types.h"

typedef struct UnkNode_020648f8 UnkNode_020648f8;
typedef struct UnkObj_02066ca4 UnkObj_02066ca4;
typedef struct UnkObj_02066d74 UnkObj_02066d74;
typedef struct UnkObj_02066f94 UnkObj_02066f94;
typedef struct UnkType_02064de0 UnkType_02064de0;
typedef struct W20Map W20Map;
typedef struct W20MapNode W20MapNode;
typedef struct W20Scene_UiScene_CreateObjects W20Scene_UiScene_CreateObjects;
typedef struct W20Scene_UiScene_DestroyObjects W20Scene_UiScene_DestroyObjects;
typedef struct W20Scene_UiScene_DisableObjects W20Scene_UiScene_DisableObjects;
typedef struct W20Scene_UiScene_EnableObjects W20Scene_UiScene_EnableObjects;
typedef struct W20Scene_UiScene_ReplaceFont W20Scene_UiScene_ReplaceFont;
typedef struct W20Scene_UiScene_SetVisible W20Scene_UiScene_SetVisible;

struct UnkType_02064de0 {
    u32 f0;
    u32 type;
};

struct W20MapNode {
    u32 f0;
    W20MapNode *left;
    W20MapNode *right;
    u32 fc;
    u32 key;
};

struct W20Map {
    W20MapNode *root;
};

struct UnkNode_020648f8 {
    s32 height;
    UnkNode_020648f8 *left;
    UnkNode_020648f8 *right;
    UnkNode_020648f8 *parent;
    u32 key;
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

s32 UiSceneManager_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    UiDrawLayer_ctor((UiDrawLayer *)((u8 *)p0 + 0xc));
    *(u8 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    return (s32)p0;
}

s32 UiSceneManager_dtor(s32 p0) {
    ((s32 (*)(...))UiDrawLayer_dtor)(((u8 *)p0 + 0xc));
    return (s32)p0;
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
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

extern "C" void UiSceneManager_AddScenes(UnkTree_02064878 *t, u32 *data) {
    u32 count = *data++;
    u32 i;
    for (i = 0; i < count; i++) {
        UiScene *o = (UiScene *)_Znwm(0x34);
        UiScene *n;
        if (o != 0) {
            o = UiScene_ctor(o, (UiSceneRes *)data);
        }
        o->left = 0;
        o->right = 0;
        o->parent = 0;
        o->height = 0;
        n = t->root;
        if (n == 0) {
            t->root = o;
        } else {
            while (n != 0) {
                BOOL eq = FALSE;
                if (!(n->key < o->key) && !(o->key < n->key)) {
                    eq = TRUE;
                }
                if (eq) {
                    goto next;
                }
                if (n->key < o->key) {
                    if (n->right != 0) {
                        n = n->right;
                    } else {
                        n->right = o;
                        o->parent = n;
                        break;
                    }
                } else {
                    if (n->left != 0) {
                        n = n->left;
                    } else {
                        n->left = o;
                        o->parent = n;
                        break;
                    }
                }
            }
            ((void (*)(UnkTree_02064878 *))UiSceneManager_Rebalance)(t);
        }
    next:
        data += 6;
    }
}

#pragma always_inline on
static inline UnkNode_020648f8 *Find_020648f8(UiSceneManager *t, u32 key) {
    u32 k = key;
    return (UnkNode_020648f8 *)UiSceneManager_FindScene((UnkTree_02064f04 *)t, &k);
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

static inline void Remove_020648f8(UiSceneManager *t, UnkNode_020648f8 *n) {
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
        if (t->sceneRoot != (UiScene *)n) {
            return;
        }
        link = (UnkNode_020648f8 **)&t->sceneRoot;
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
            UiSceneManager_Rebalance(t, (UnkNode_02064f34 *)s);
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
            UiSceneManager_Rebalance(t, (UnkNode_02064f34 *)sp);
        }
    } else if (n->left != NULL) {
        *link = n->left;
        n->left->parent = n->parent;
        UiSceneManager_Rebalance(t, (UnkNode_02064f34 *)n->parent);
    } else if (n->right != NULL) {
        *link = n->right;
        n->right->parent = n->parent;
        UiSceneManager_Rebalance(t, (UnkNode_02064f34 *)n->parent);
    } else {
        *link = 0;
        UiSceneManager_Rebalance(t, (UnkNode_02064f34 *)n->parent);
    }
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->height = 0;
}

extern "C" void UiSceneManager_RemoveScenes(UiSceneManager *t, UnkEnt_020648f8 *e) {
    u32 i;
    u32 count = *(u32 *)e;
    e = (UnkEnt_020648f8 *)((u32 *)e + 1);
    for (i = 0; i < count; e++, i++) {
        u32 k = e->key;
        UnkNode_020648f8 *n = (UnkNode_020648f8 *)UiSceneManager_FindScene((UnkTree_02064f04 *)t, &k);
        UnkNode_020648f8 *m = Find_020648f8(t, k);
        if (m != NULL) {
            UiScene_DestroyObjects((W20Scene_UiScene_DestroyObjects *)m);
        }
        Remove_020648f8(t, n);
        if (n != NULL) {
            if (n != NULL) {
                UiScene_dtor((u8 *)n);
                _ZdlPv(n);
            }
        }
    }
}

#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

extern "C" BOOL UiSceneManager_LoadScene(UnkMgr_02064a0c *p, u32 key, s32 a, s32 b) {
    UiScene *s;
    if (UiSceneManager_IsSceneLoaded(p, key)) {
        return TRUE;
    }
    s = UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        UiScene_CreateObjects((W20Scene_UiScene_CreateObjects *)s, b);
        UiScene_SetVisible((W20Scene_UiScene_SetVisible *)s, a);
        p->f3c = 0;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_ReplaceFont {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_ReplaceFont {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_ReplaceFont *left;
    W20Scene_UiSceneManager_ReplaceFont *right;
    W20Scene_UiSceneManager_ReplaceFont *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_ReplaceFont *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiSceneManager_ReplaceFont(void *p, u32 key, s32 a, s32 b) {
    W20Scene_UiSceneManager_ReplaceFont *s = (W20Scene_UiSceneManager_ReplaceFont *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        UiScene_ReplaceFont((W20Scene_UiScene_ReplaceFont *)s, a, b);
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_UnloadScene {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_UnloadScene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_UnloadScene *left;
    W20Scene_UiSceneManager_UnloadScene *right;
    W20Scene_UiSceneManager_UnloadScene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_UnloadScene *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiSceneManager_UnloadScene(void *p, u32 key) {
    W20Scene_UiSceneManager_UnloadScene *s = (W20Scene_UiSceneManager_UnloadScene *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        UiScene_DestroyObjects((W20Scene_UiScene_DestroyObjects *)s);
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiSceneManager_PlayAnimTo : W20MapBase0, W20MapNode {
};

static inline void *W20Map_Owner(W20MapNode *n) {
    return static_cast<W20MapOwner_UiSceneManager_PlayAnimTo *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20VBase {
    W20_VTABLE
};
struct W20MapVOwner_UiSceneManager_PlayAnimTo : W20VBase, W20MapNode {
};

static inline W20MapVOwner_UiSceneManager_PlayAnimTo *W20Map_Find(W20Map *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiSceneManager_PlayAnimTo *>(((W20MapNode * (*)(W20Map *, const u32 *))UiObjectRegistry_FindNode)(m, &k));
}
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_PlayAnimTo {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_PlayAnimTo {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_PlayAnimTo *left;
    W20Scene_UiSceneManager_PlayAnimTo *right;
    W20Scene_UiSceneManager_PlayAnimTo *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_PlayAnimTo *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" s32 UiSceneManager_PlayAnimTo(void *p, u32 key, s32 a, s32 b) {
    return UiObjectRegistry_PlayAnimTo(&gUiObjects, key, a, b);
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiSceneManager_JumpToLabel(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)(...))UiObjectRegistry_PlayAnim)(((u8 *)&gUiObjects), p1, p2, p2, p2, 0, 1, p3);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_PlayAnim {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_PlayAnim {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_PlayAnim *left;
    W20Scene_UiSceneManager_PlayAnim *right;
    W20Scene_UiSceneManager_PlayAnim *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_PlayAnim *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" s32 UiSceneManager_PlayAnim(void *p, u32 key, s32 a, s32 b, u8 c, u8 d) {
    return UiObjectRegistry_PlayAnim(&gUiObjects, key, a, b, b, c, 1, d);
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_PlayLoopingAnim {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_PlayLoopingAnim {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_PlayLoopingAnim *left;
    W20Scene_UiSceneManager_PlayLoopingAnim *right;
    W20Scene_UiSceneManager_PlayLoopingAnim *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_PlayLoopingAnim *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" s32 UiSceneManager_PlayLoopingAnim(void *p, u32 key, s32 a, s32 b, s32 c, u8 d, s32 e, u8 f) {
    if (e != -1) {
        e++;
    }
    return UiObjectRegistry_PlayAnim(&gUiObjects, key, a, b, c, d, e, f);
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Binary search tree keyed by u32 (lookup UiObjectRegistry_FindNode); nodes are embedded
 * at +4 of their owner objects (owner = node - 4). */

struct W20MapOwner_UiSceneManager_SetAnimProgress : W20MapBase0, W20MapNode {
};

static inline void *W20Map_Owner_UiSceneManager_SetAnimProgress(W20MapNode *n) {
    return static_cast<W20MapOwner_UiSceneManager_SetAnimProgress *>(n);
}

/* polymorphic owner: vtable at +0, node at +4 */
struct W20MapVOwner_UiSceneManager_SetAnimProgress : W20VBase, W20MapNode {
};

static inline W20MapVOwner_UiSceneManager_SetAnimProgress *W20Map_Find_UiSceneManager_SetAnimProgress(W20Map *m, u32 key) {
    u32 k = key;
    return static_cast<W20MapVOwner_UiSceneManager_SetAnimProgress *>(((W20MapNode * (*)(W20Map *, const u32 *))UiObjectRegistry_FindNode)(m, &k));
}
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_SetAnimProgress {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_SetAnimProgress {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_SetAnimProgress *left;
    W20Scene_UiSceneManager_SetAnimProgress *right;
    W20Scene_UiSceneManager_SetAnimProgress *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_SetAnimProgress *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" s32 UiSceneManager_SetAnimProgress(void *p, u32 key, s32 a, s32 b, s32 c) {
    return UiObjectRegistry_SetAnimProgress(&gUiObjects, key, a, b, c);
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiSceneManager_PauseAnim(void) {
    ((s32 (*)(...))UiObjectRegistry_PauseAnim)(((u8 *)&gUiObjects));
}

void UiSceneManager_ResumeAnim(void) {
    ((s32 (*)(...))UiObjectRegistry_ResumeAnim)(((u8 *)&gUiObjects));
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

struct UnkLink_02064b48_UiSceneManager_Update {
    W20Obj *obj;
    UnkLink_02064b48_UiSceneManager_Update *next;
};

extern "C" void UiSceneManager_Update(UiSceneManager *l) {
    UnkLink_02064b48_UiSceneManager_Update *n = (UnkLink_02064b48_UiSceneManager_Update *)l->updateHead;
    while (n != 0) {
        UnkLink_02064b48_UiSceneManager_Update *next = n->next;
        n->obj->v12();
        n = next;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiSceneManager_IsAnimFinished(void) {
    ((s32 (*)(...))UiObjectRegistry_IsAnimFinished)(((u8 *)&gUiObjects));
}

void UiSceneManager_Draw(s32 p0, s32 p1) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0x40);
    if (t0 == 0) {
        ((s32 (*)(...))UiDrawLayer_Draw)(((u8 *)p0 + 0xc), p1, t0);
    }
}

s32 UiSceneManager_ShowObject(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x48))(t0, p2);
        return 1;
    }
    return 0;
}

s32 UiSceneManager_HideObject(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x4c))(t0, p2);
        return 1;
    }
    return 0;
}

s32 UiSceneManager_EditTransform(void) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))UiObject_EditTransform)();
        return t1;
    }
    return 0;
}

void UiSceneManager_FindObject(void) {
    ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
}

s32 UiSceneManager_SetTextSource(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_FindText)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x11c) = p2;
        return 1;
    }
    return 0;
}

s32 UiSceneManager_SetText(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_FindText)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        s32 t1 = UiText_SetString(t0, p2);
        return t1;
    }
    return 0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_SetTextFromScene {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_SetTextFromScene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_SetTextFromScene *left;
    W20Scene_UiSceneManager_SetTextFromScene *right;
    W20Scene_UiSceneManager_SetTextFromScene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_SetTextFromScene *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" s32 UiSceneManager_SetTextFromScene(void *p, u32 key, s32 a, u32 key2) {
    void *o = UiObjectRegistry_FindText(&gUiObjects, key);
    W20Scene_UiSceneManager_SetTextFromScene *s = (W20Scene_UiSceneManager_SetTextFromScene *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key2);
    if (s != 0 && o != 0) {
        return UiText_SetStringFromPackage((s32)o, a, s->f30);
    }
    return 0;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiSceneManager_SetTexture(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_FindTexture)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        s32 t1 = UiTexture_SetTexture(t0, p2);
        return t1;
    }
    return 0;
}

void UiSceneManager_SetAnimOverrides(void) {
    ((s32 (*)(...))UiObjectRegistry_SetAnimOverrides)(((u8 *)&gUiObjects));
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_GetString {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_GetString {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_GetString *left;
    W20Scene_UiSceneManager_GetString *right;
    W20Scene_UiSceneManager_GetString *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_GetString *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" s32 UiSceneManager_GetString(void *p, u32 key, s32 a) {
    W20Scene_UiSceneManager_GetString *s = (W20Scene_UiSceneManager_GetString *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        return ((s32 (*)(W20Scene_UiSceneManager_GetString *, s32))UiScene_GetString)(s, a);
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_PauseScene {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_PauseScene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_PauseScene *left;
    W20Scene_UiSceneManager_PauseScene *right;
    W20Scene_UiSceneManager_PauseScene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_PauseScene *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" BOOL UiSceneManager_PauseScene(void *p, u32 key) {
    W20Scene_UiSceneManager_PauseScene *s = (W20Scene_UiSceneManager_PauseScene *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        s->f2d = 1;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_ResumeScene {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_ResumeScene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_ResumeScene *left;
    W20Scene_UiSceneManager_ResumeScene *right;
    W20Scene_UiSceneManager_ResumeScene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_ResumeScene *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" BOOL UiSceneManager_ResumeScene(void *p, u32 key) {
    W20Scene_UiSceneManager_ResumeScene *s = (W20Scene_UiSceneManager_ResumeScene *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        s->f2d = 0;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_IsSceneLoaded {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_IsSceneLoaded {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_IsSceneLoaded *left;
    W20Scene_UiSceneManager_IsSceneLoaded *right;
    W20Scene_UiSceneManager_IsSceneLoaded *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_IsSceneLoaded *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" u8 UiSceneManager_IsSceneLoaded(void *p, u32 key) {
    W20Scene_UiSceneManager_IsSceneLoaded *s = (W20Scene_UiSceneManager_IsSceneLoaded *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        return s->f2c;
    }
    return 0;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_DisableScene {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_DisableScene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_DisableScene *left;
    W20Scene_UiSceneManager_DisableScene *right;
    W20Scene_UiSceneManager_DisableScene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_DisableScene *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" BOOL UiSceneManager_DisableScene(void *p, u32 key) {
    W20Scene_UiSceneManager_DisableScene *s = (W20Scene_UiSceneManager_DisableScene *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        return UiScene_DisableObjects((W20Scene_UiScene_DisableObjects *)s);
    }
    return FALSE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_EnableScene {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_EnableScene {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_EnableScene *left;
    W20Scene_UiSceneManager_EnableScene *right;
    W20Scene_UiSceneManager_EnableScene *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_EnableScene *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" BOOL UiSceneManager_EnableScene(void *p, u32 key) {
    W20Scene_UiSceneManager_EnableScene *s = (W20Scene_UiSceneManager_EnableScene *)UiSceneManager_FindScene((UnkTree_02064f04 *)p, &key);
    if (s != 0) {
        return UiScene_EnableObjects((W20Scene_UiScene_EnableObjects *)s);
    }
    return FALSE;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiSceneManager_GetText(void) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_FindText)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        return *(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x120) + 0x18);
    }
    return 0;
}

s32 UiSceneManager_IsPointInHitArea(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), p3);
    if (t0 != 0) {
        s32 t1 = *(u32 *)(t0 + 0xe4);
        if (t1 != 0) {
            s32 t2 = UiPointer_ContainsPoint((UnkObj_02066f94 *)t1, p1, p2);
            return t2;
        }
    }
    return 0;
}

s32 UiSceneManager_IsPointInPointer(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = (s32)UiObjectRegistry_FindPointer((UiObjectRegistry *)((u8 *)&gUiObjects), p3);
    if (t0 != 0) {
        s32 t1 = UiPointer_ContainsPoint((UnkObj_02066f94 *)t0, p1, p2);
        return t1;
    }
    return 0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiSceneManager_GetObjectBounds {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiSceneManager_GetObjectBounds {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiSceneManager_GetObjectBounds *left;
    W20Scene_UiSceneManager_GetObjectBounds *right;
    W20Scene_UiSceneManager_GetObjectBounds *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiSceneManager_GetObjectBounds *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

struct UnkObj_02064de0 {
    W20_VTABLE
    u8 pad4[0xcc];
    UnkType_02064de0 *fd0;
    u8 padd4[0x24];
    UnkInfo_02064de0 info;
};

extern "C" BOOL UiSceneManager_GetObjectBounds(void *p, u32 key, UnkInfo_02064de0 *out) {
    UnkObj_02064de0 *o = (UnkObj_02064de0 *)UiObjectRegistry_Find(&gUiObjects, key);
    if (o != 0) {
        u32 type = o->fd0->type;
        if (type == 0x4247534d || type == 0x54524150) {
            return FALSE;
        }
        o->v46(&o->info);
        {
            s32 x = o->info.a.x;
            s32 y = o->info.a.y;
            out->a.y = y;
            out->a.x = x;
        }
        {
            s32 x = o->info.b.x;
            s32 y = o->info.b.y;
            out->b.y = y;
            out->b.x = x;
        }
        {
            s32 x = o->info.c.x;
            s32 y = o->info.c.y;
            out->c.y = y;
            out->c.x = x;
        }
        {
            s32 x = o->info.d.x;
            s32 y = o->info.d.y;
            out->d.y = y;
            out->d.x = x;
        }
        out->e = o->info.e;
        out->f = o->info.f;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiSceneManager_SwapTexture(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        if (*(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4) == 0x52545854) {
            UiTexture_SwapTexture((UnkObj_02066ca4 *)t0, p2, p3);
        }
    }
}

void UiSceneManager_LoadTextureFile(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        if (*(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4) == 0x52545854) {
            UiTexture_LoadTextureFile((UnkObj_02066d74 *)t0, (const char *)p2, p3);
        }
    }
}

s32 UiSceneManager_IsTextureLoading(void) {
    s32 t0 = ((s32 (*)(...))UiObjectRegistry_Find)(((u8 *)&gUiObjects));
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)(t0 + 0xd0) + 0x4);
        if (t1 == 0x52545854) {
            s32 t2 = ((s32 (*)(...))UiTexture_IsUploadPending)(t0, 0x52545854, t1);
            return t2;
        }
    }
    return 0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

extern "C" UiScene *UiSceneManager_FindScene(UnkTree_02064f04 *t, const u32 *key) {
    UiScene *n = t->root;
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
static inline UnkNode_02064f34 *RotLL_02064f34(UiSceneManager *t, UnkNode_02064f34 **link) {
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
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)x);
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)n);
    return n;
}

static inline UnkNode_02064f34 *RotRR_02064f34(UiSceneManager *t, UnkNode_02064f34 **link) {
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
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)x);
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)n);
    return n;
}

static inline UnkNode_02064f34 *RotLR_02064f34(UiSceneManager *t, UnkNode_02064f34 **link) {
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
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)y);
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)x);
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)n);
    return n;
}

static inline UnkNode_02064f34 *RotRL_02064f34(UiSceneManager *t, UnkNode_02064f34 **link) {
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
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)x);
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)y);
    UiSceneManager_UpdateNodeHeight(t, (UiScene *)n);
    return n;
}

extern "C" void UiSceneManager_Rebalance(UiSceneManager *t, UnkNode_02064f34 *n) {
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
            link = (UnkNode_02064f34 **)&t->sceneRoot;
        }
        bal = UiSceneManager_GetNodeBalance(t, (UiScene *)n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (UiSceneManager_GetNodeBalance(t, (UiScene *)n->left) >= 0) {
                        n = RotLL_02064f34(t, link);
                    } else {
                        n = RotLR_02064f34(t, link);
                    }
                } else {
                    if (UiSceneManager_GetNodeBalance(t, (UiScene *)n->right) <= 0) {
                        n = RotRR_02064f34(t, link);
                    } else {
                        n = RotRL_02064f34(t, link);
                    }
                }
                bal = UiSceneManager_GetNodeBalance(t, (UiScene *)n);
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

extern "C" s32 UiSceneManager_GetNodeBalance(void *t, UiScene *n) {
    UiScene *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UiScene *r = n->right;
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

extern "C" void UiSceneManager_UpdateNodeHeight(void *t, UiScene *n) {
    UiScene *l = n->left;
    s32 hl = 0;
    s32 hr = 0;
    UiScene *r = n->right;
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

