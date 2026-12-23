// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiScene.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Text/UiStringTable.h"

extern "C" void _ZdaPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma thumb on

s32 UiScene_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 != 0) {
        _ZdaPv((void *)t0);
        *(u32 *)((u8 *)p0 + 0x28) = 0;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x10);
    if (t1 != 0) {
        _ZdaPv((void *)t1);
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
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

struct W20SceneEntry_UiScene_CreateObjects {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_CreateObjects {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_CreateObjects *left;
    W20Scene_UiScene_CreateObjects *right;
    W20Scene_UiScene_CreateObjects *parent;
    void *f10;
    u32 f14;
    u32 f18;
    UiSceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_CreateObjects *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiScene_CreateObjects(W20Scene_UiScene_CreateObjects *p, s32 a) {
    u32 i;
    if (p->f2c == 1) {
        return;
    }
    p->f2c = 1;
    UiScene_CalcObjectMemorySize((W20Scene_UiScene_CalcObjectMemorySize *)p);
    p->f10 = _Znam(p->f18);
    gUiObjects.createPtr = (u8 *)p->f10;
    for (i = 0; i < *p->f24; i++) {
        ((void (*)(UiObjectRegistry *, u32, u32, s32))UiObjectRegistry_Create)(&gUiObjects, *p->f28[i].key, p->f30, a);
        p->f28[i].obj = (W20Obj *)UiObjectRegistry_Find(&gUiObjects, *p->f28[i].key);
    }
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].obj != 0) {
            p->f28[i].obj->v40();
            p->f28[i].obj->v45();
            p->f28[i].obj->v42(p);
        }
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiScene_ReplaceFont {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_ReplaceFont {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_ReplaceFont *left;
    W20Scene_UiScene_ReplaceFont *right;
    W20Scene_UiScene_ReplaceFont *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_ReplaceFont *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiScene_ReplaceFont(W20Scene_UiScene_ReplaceFont *p, s32 a, s32 b) {
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].obj != 0) {
            p->f28[i].obj->v41(a, b);
        }
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiScene_SetVisible {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_SetVisible {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_SetVisible *left;
    W20Scene_UiScene_SetVisible *right;
    W20Scene_UiScene_SetVisible *parent;
    void *f10;
    u32 f14;
    u32 f18;
    UiSceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_SetVisible *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiScene_SetVisible(W20Scene_UiScene_SetVisible *p, s32 a) {
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        p->f28[i].obj = (W20Obj *)UiObjectRegistry_Find(&gUiObjects, *p->f28[i].key);
        if (p->f28[i].obj != 0) {
            if (a) {
                p->f28[i].obj->v24();
            } else {
                p->f28[i].obj->v25();
            }
        }
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiScene_DestroyObjects {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_DestroyObjects {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_DestroyObjects *left;
    W20Scene_UiScene_DestroyObjects *right;
    W20Scene_UiScene_DestroyObjects *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_DestroyObjects *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiScene_DestroyObjects(W20Scene_UiScene_DestroyObjects *p) {
    u32 i;
    if (p->f2c != 0) {
        p->f2c = 0;
        for (i = 0; i < *p->f24; i++) {
            UiObjectRegistry_Destroy(&gUiObjects, *p->f28[i].key);
            p->f28[i].obj = 0;
        }
        if (p->f10 != 0) {
            _ZdaPv(p->f10);
            p->f10 = 0;
        }
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiScene_CalcObjectMemorySize {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_CalcObjectMemorySize {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_CalcObjectMemorySize *left;
    W20Scene_UiScene_CalcObjectMemorySize *right;
    W20Scene_UiScene_CalcObjectMemorySize *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_CalcObjectMemorySize *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" void UiScene_CalcObjectMemorySize(W20Scene_UiScene_CalcObjectMemorySize *p) {
    u32 sum = 0;
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].key != 0) {
            sum += UiObjectRegistry_GetObjectSize(&gUiObjects, *p->f28[i].key, (u8 *)p->f30);
        }
    }
    p->f18 = sum;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiScene_GetString(u8 *p0, s32 p1) {
    return ((s32 (*)(...))UiStringTable_FindString)((*(u32 *)((u8 *)p0 + 0x30) + 0x2a4), p1, *(u32 *)((u8 *)p0 + 0x30));
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiScene_EnableObjects {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_EnableObjects {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_EnableObjects *left;
    W20Scene_UiScene_EnableObjects *right;
    W20Scene_UiScene_EnableObjects *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_EnableObjects *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" BOOL UiScene_EnableObjects(W20Scene_UiScene_EnableObjects *p) {
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].obj != 0) {
            p->f28[i].obj->v14();
        }
    }
    return TRUE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
/* Object set built from a resource table (ctor UiScene_ctor): entries of
 * {key pointer, object} looked up in the global registry gUiObjects. */

struct W20SceneEntry_UiScene_DisableObjects {
    u32 *key;
    W20Obj *obj;
};

struct W20Scene_UiScene_DisableObjects {
    s32 h;               /* AVL node (tree keyed by f20) */
    W20Scene_UiScene_DisableObjects *left;
    W20Scene_UiScene_DisableObjects *right;
    W20Scene_UiScene_DisableObjects *parent;
    void *f10;
    u32 f14;
    u32 f18;
    W20SceneRes *f1c;
    u32 f20;
    u32 *f24;
    W20SceneEntry_UiScene_DisableObjects *f28;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    u32 f30;
};

extern "C" BOOL UiScene_DisableObjects(W20Scene_UiScene_DisableObjects *p) {
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].obj != 0) {
            p->f28[i].obj->v15();
        }
    }
    return TRUE;
}

#pragma thumb reset
#pragma optimize_for_size reset

