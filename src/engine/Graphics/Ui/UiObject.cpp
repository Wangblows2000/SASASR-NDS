// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/types.h"

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 UiObject_ctor(u8 *p0) {
    UiObjectMapNode_ctor(((u8 *)p0 + 0x4));
    *(u32 *)p0 = (u32)UiObject_vtable;
    UiDrawListNode_ctor(((u8 *)p0 + 0x18));
    UiUpdateListNode_ctor(((u8 *)p0 + 0x24));
    UiObject_InitState((UnkStruct_020632c8 *)p0, 0);
    return (s32)p0;
}

void UiObjectMapNode_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

void UiDrawListNode_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

void UiUpdateListNode_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Base of the object family around 0x02063218 (vtable UiObject_vtable).
 * Only the slots called directly are named; slot N = byte offset N*4. */

struct W19Base {
    virtual void b00(); virtual void b01(); virtual void b02(); virtual void b03();
    virtual void b04(); virtual void b05(); virtual void b06(); virtual void b07();
    virtual void b08(); virtual void b09(); virtual void b10(); virtual void b11();
    virtual void b12(); virtual void b13();
    virtual void Apply();    /* slot 14 (0x38) */
    virtual void Release();  /* slot 15 (0x3c) */
    virtual void b16();
    virtual void Detach();   /* slot 17 (0x44) */
    virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21();
    virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25();
    virtual void b26(); virtual void b27();
    virtual void Reset();    /* slot 28 (0x70) */
};

#pragma thumb on
extern "C" UiObject *UiObject_dtor(UiObject *o) {
    o->vtable = UiObject_vtable;
    ((W19Base *)o)->Detach();
    ((W19Base *)o)->Release();

    return o;
}
#pragma thumb reset

/* Base of the object family around 0x02063218 (vtable UiObject_vtable).
 * Only the slots called directly are named; slot N = byte offset N*4. */

extern "C" {
}

#pragma thumb on
extern "C" UiObject *UiObject_deletingDtor(UiObject *o) {
    o->vtable = UiObject_vtable;
    ((W19Base *)o)->Detach();
    ((W19Base *)o)->Release();
    _ZdlPv(o);
    return o;
}
#pragma thumb reset

/* Base of the object family around 0x02063218 (vtable UiObject_vtable).
 * Only the slots called directly are named; slot N = byte offset N*4. */

#pragma thumb on
extern "C" UiObject *UiObject_dtorBase(UiObject *o) {
    o->vtable = UiObject_vtable;
    ((W19Base *)o)->Detach();
    ((W19Base *)o)->Release();

    return o;
}

extern "C" void UiObject_InitState(UnkStruct_020632c8 *o, void *res) {
    s32 i;
    o->fd0 = res;
    o->b0 = 1;
    o->b5 = 0;
    o->b1 = 0;
    o->b2 = 0;
    o->fcf = 0;
    o->fd8 = 0;
    o->fc8 = 0;
    o->fe8 = 0;
    o->ff0[0] = gUiSceneManager.createLayerKey;
    o->fec = UiSceneManager_FindDrawLayer(&gUiSceneManager, o->ff0[0]);
    o->fe0 = 0;
    for (i = 0; i < 4; i++) {
        o->f6c[i] = 0;
        o->f7c[i] = 0;
        o->f8c[i] = 0;
        o->fbc[i] = 0;
        o->f9c[i] = 0;
        o->fac[i] = 0;
    }
    o->fc0 = 0;
    o->fc4 = 0;
    o->f18 = o;
    o->f24 = o;
}
#pragma thumb reset

#pragma always_inline on
static inline BOOL KeyEq(u32 a, u32 b) {
    BOOL r = FALSE;
    if (!(a < b) && !(b < a)) {
        r = TRUE;
    }
    return r;
}

#pragma thumb on
UiMapNode *UiSceneManager_FindDrawLayer(UiSceneManager *t, u32 key) {
    UiMapNode *n;
    if (key == 0) {
        return &t->defaultLayer.mapNode;
    }
    n = (UiMapNode *)t->layers;
    while (n != NULL) {
        if (KeyEq(n->key, key)) {
            break;
        }
        if (n->key < key) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiObject_IsAnimFinished(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1c) >> 0x1f) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Base of the object family around 0x02063218 (vtable UiObject_vtable).
 * Only the slots called directly are named; slot N = byte offset N*4. */

struct UnkStruct_020633d8 : W19Base {
    u8 pad4[0xe8];
    void *fec;
    u32 ff0;
};

#pragma thumb on
extern "C" void UiObject_Init(UnkStruct_020633d8 *o) {
    o->fec = UiSceneManager_FindDrawLayer((UiSceneManager *)((u8 *)&gUiSceneManager), o->ff0);
    o->Reset();
    o->Apply();
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

struct Obj_02063404 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e();
    virtual void v0f(); /* 0x3c */
    virtual void v10();
    virtual void v11(); /* 0x44 */
};

extern "C" void UiObject_Shutdown(Obj_02063404 *o) {
    o->v0f();
    o->v11();
}

#pragma thumb reset

#pragma optimize_for_size on
/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#define W19_V4(a) virtual void g##a##_0(); virtual void g##a##_1(); virtual void g##a##_2(); virtual void g##a##_3();

struct W19TextObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Set(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); /* slot 4 (0x10) */
    virtual void v05();
    virtual void v06();
    virtual void v07();
    W19_V4(1) W19_V4(2) W19_V4(3) W19_V4(4) W19_V4(5)
    virtual void Fail(); /* slot 28 (0x70) */
    virtual void s29();
    virtual void s30();
    virtual void s31();
    W19_V4(8)
    virtual void s36();
    virtual void Update(); /* slot 37 (0x94) */

    u8 pad4[0x2c];
    u8 f30[0x1e];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    u8 pad5c[0xc];
    u32 f68;
    u8 pad6c[0x56];
    u16 fc2;
    u8 padc4[8];
    u16 fcc;
    u8 fce;
    u8 fcf;
    void *fd0;
    void *fd4;
    u8 padd8[0x44];
    u8 f11c[0x38];
    void *f154;
};

#pragma thumb on
extern "C" BOOL UiObject_PlayAnim(W19TextObj *o, u32 a, u32 b, u32 c, u8 d, u32 e, u8 f) {
    W19TblEnt *e1 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindKeyframe)(o->fd4, a);
    W19TblEnt *e2 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindKeyframe)(o->fd4, b);
    W19TblEnt *e3 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindKeyframe)(o->fd4, c);
    if (e1 == NULL || e2 == NULL || e3 == NULL) {
        o->Fail();
        return FALSE;
    }
    o->fc2 = e;
    o->Set(e1->f4, e2->f4, e3->f4, d, e, f);
    return TRUE;
}
#pragma thumb reset

/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#pragma thumb on
extern "C" BOOL UiObject_PlayAnimTo(W19TextObj *o, u32 key, u32 x) {
    W19TblEnt *e = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindKeyframe)(o->fd4, key);
    if (e == NULL) {
        o->Fail();
        return FALSE;
    }
    o->fc2 = 1;
    o->Set(o->f68, o->f68, e->f4, x, 1, 1);
    return TRUE;
}
#pragma thumb reset

/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#pragma thumb on
extern "C" BOOL UiObject_SetAnimProgress(W19TextObj *o, u32 a, u32 b, float t) {
    W19TblEnt *e1 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindKeyframe)(o->fd4, a);
    W19TblEnt *e2 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindKeyframe)(o->fd4, b);
    if (e1 == NULL || e2 == NULL) {
        o->Fail();
        return FALSE;
    } else {
        float f1 = (float)e1->f4;
        float f2 = (float)e2->f4;
        s32 v = (s32)(f1 + t * (f2 - f1));
        o->Set(v, v, v, 0, 1, 1);
        return TRUE;
    }
}
#pragma thumb reset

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

extern "C" void UiObject_StartAnim(W20Obj *p, s32 a, s32 b, s32 c, u8 d, s32 e) {
    p->b3 = 1;
    if (a == b && a == c && e != -1) {
        p->b3 = 0;
        if (p->f5c != a) {
            p->b4 = 1;
        }
    }
    p->f58 = d;
    p->fc2 = e;
    p->f5c = a;
    p->f68 = a;
    p->fc8 = 0;
    p->b4 = 1;
    p->f64 = b;
    p->f60 = c;
    p->v50();
    p->v16();
    p->v20();
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiObject_PauseAnim(u8 *p0) {
    s32 t0 = (*(u8 *)((u8 *)p0 + 0xce) & ~8);
    *(u8 *)((u8 *)p0 + 0xce) = t0;
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x44))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x44), t0);
}

void UiObject_ResumeAnim(u8 *p0) {
    s32 t0 = (*(u8 *)((u8 *)p0 + 0xce) | 8);
    *(u8 *)((u8 *)p0 + 0xce) = t0;
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x40))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x40), t0);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
extern "C" void UiObject_Update(W20Obj *p) {
    if (p->b3 && p->fe8[0x2d] == 0) {
        p->v47();
    }
    if (!p->b3 && p->f3b == 0) {
        p->v17();
    }
    if (p->fcc != 0 && !p->b1) {
        p->v16();
    }
    if (p->b2 == 1 && !p->b3) {
        p->v21();
    }
    if (!p->b4 && p->fe0 != NULL) {
        p->b4 = p->fe0->b4;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

