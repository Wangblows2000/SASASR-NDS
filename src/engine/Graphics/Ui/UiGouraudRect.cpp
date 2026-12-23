// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Math/UiMath.h"

typedef struct UnkVec_020619a0 UnkVec_020619a0;
typedef struct UnkXform_020619a0 UnkXform_020619a0;

struct UnkXform_020619a0 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
};

struct UnkVec_020619a0 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
};

extern "C" void _ZdlPv(void *p);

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
extern "C" BOOL UiGouraudRect_SetAnimProgress(W19TextObj *o, u32 a, u32 b, float t) {
    W19TblEnt *e1 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(o->fd4, a);
    W19TblEnt *e2 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(o->fd4, b);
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

/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#pragma thumb on
extern "C" UnkStruct_020616f4 *UiGouraudRect_ctor(UnkStruct_020616f4 *o, UnkStruct_020616f4_Res *res) {
    UiGouraudRectDef *sub;
    ((void (*)(UnkStruct_020616f4 *, UnkStruct_020616f4_Res *))UiObject_ctor)(o, res);
    o->vtbl = UiGouraudRect_vtable;
    o->fd0 = res;
    sub = res->f8;
    o->f154 = sub;
    o->f154->track = (UiKeyframeTrack *)UiKeyframeBank_FindTrack((UiKeyframeBank *)(res->fc + 0x2ac), sub->trackKey);
    sub = o->f154;
    o->fd4 = sub->track;
    o->f154->scissor = (UiObject *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), sub->scissorKey);
    o->mode = gUiCreateScreen;
    UiObject_InitState((UnkStruct_020632c8 *)o, res);
    o->f154->pointer = (UiObject *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->f154->pointerKey);
    ((W19TextObj *)o)->Fail();
    return o;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiGouraudRect_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x8);
    if (t0 != 0) {
        s32 t1 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x14) = t1;
        *(u32 *)((u8 *)p0 + 0xe0) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x14);
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x4);
    if (t2 != 0) {
        s32 t3 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x10) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x10);
    }
}

s32 UiGouraudRect_Draw(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        s32 t1 = ((u32)(*(u8 *)(t0 + 0xce) << 0x1f) >> 0x1f);
        if (t1 == 0) {
            return 0;
        }
        s32 t2 = ((s32 (*)(...))UiGroup_IsShownByAnim)(t0, t1);
        if (t2 == 0) {
            return 0;
        }
    }
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1f) >> 0x1f) != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
            s32 t3 = *(u32 *)((u8 *)p0 + 0xd8);
            if (t3 != 0) {
                if (*(u16 *)(t3 + 0x4e) == 0) {
                    return 0;
                }
            }
            UiRenderer_DrawGouraudRect((const Obj_020681b0 *)((u8 *)p0 + 0x11c), (Parent_020681b0 *)t3, (Info_020681b0 *)*(u32 *)((u8 *)p0 + 0x154));
            return 1;
        }
    }
    return 0;
}

s32 UiGouraudRect_GetSize(void) {
    return 0x158;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#pragma thumb on
extern "C" BOOL UiGouraudRect_PlayAnimTo(W19TextObj *o, u32 key, u8 x) {
    W19TblEnt *e1;
    W19TblEnt *e2;
    W19TblEnt *e3;
    void *tbl;
    tbl = o->fd4;
    e1 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframeByFrame)(tbl, o->f68);
    e2 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframeByFrame)(tbl, o->f68);
    e3 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(tbl, key);
    if (e1 == NULL || e2 == NULL || e3 == NULL) {
        o->Fail();
        return FALSE;
    }
    o->fc2 = 1;
    o->Set(e1->f4, e2->f4, e3->f4, x, 1, 1);
    return TRUE;
}
#pragma thumb reset

/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#pragma thumb on
extern "C" BOOL UiGouraudRect_PlayAnim(W19TextObj *o, u32 a, u32 b, u32 c, u8 d, u32 e, u8 f) {
    W19TblEnt *e1 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(o->fd4, a);
    W19TblEnt *e2 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(o->fd4, b);
    W19TblEnt *e3 = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(o->fd4, c);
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
extern "C" void UiGouraudRect_ApplyAnimFrame(W19TextObj *o) {
    ((void (*)(void *, void *, void *, u32, u32, u8))UiKeyframeTrack_EvaluateGouraud)(o->fd4, o->f30, o->f11c, o->f68, o->f58, o->fcf);
    o->fcc = o->f4e;
    o->Update();
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiObject_UpdateTransform(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
/* Text/sprite object family around 0x02061600..0x02061a00 (vtable UiGouraudRect_vtable).
 * Lookup table at +0xd4 searched with UiKeyframeTrack_FindGouraudKeyframe / UiKeyframeTrack_FindGouraudKeyframeByFrame. */

#pragma thumb on
extern "C" BOOL UiGouraudRect_SampleAnimAtLabel(W19TextObj *o, void *a, u32 key) {
    u8 buf[0x38];
    W19TblEnt *e = ((W19TblEnt * (*)(void *, u32))UiKeyframeTrack_FindGouraudKeyframe)(o->fd4, key);
    if (e == NULL) {
        return FALSE;
    }
    ((void (*)(void *, void *, void *, u32, u32, u8))UiKeyframeTrack_EvaluateGouraud)(o->fd4, a, buf, e->f4, o->f58, o->fcf);
    o->fcc = o->f4e;
    return TRUE;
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
struct UnkObj_020619a0 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    u8 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkXform_020619a0 f11c;
};
extern "C" void Mtx43_TransformVec4(UnkVec_020619a0 *a, s32 *m, UnkVec_020619a0 *b);
#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_020619a0(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

extern "C" void UiGouraudRect_GetBounds(UnkObj_020619a0 *o, UiQuad *out) {
    UnkVec_020619a0 v[4];
    UiGouraudRectDef *info;
    UnkXform_020619a0 *x;
    s32 x0;
    s32 x1;
    UiKeyframeTrack *r;
    s32 w;
    s32 h;
    s32 y0;
    s32 y1;
    info = (UiGouraudRectDef *)o->v31();
    x = &o->f11c;
    r = info->track;
    w = FxMul_020619a0(info->pivotX << 8, x->f14);
    h = FxMul_020619a0(info->pivotY * 0xc0, x->f18);
    x0 = -w;
    x1 = FxMul_020619a0(r->width << 8, x->f14) - w;
    y0 = -h;
    y1 = FxMul_020619a0(r->height * 0xc0, x->f18) - h;
    s32 m[12];
    u32 i;
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = 0x1000;
    v[0].w = 0x1000;
    v[1].x = x1;
    v[1].y = y0;
    v[1].z = 0x1000;
    v[1].w = 0x1000;
    v[2].x = x1;
    v[2].y = y1;
    v[2].z = 0x1000;
    v[2].w = 0x1000;
    v[3].x = x0;
    v[3].y = y1;
    v[3].z = 0x1000;
    v[3].w = 0x1000;
    UiRenderer_BuildMatrix(m, (UnkXform_02067c40 *)x, info->pivotX, info->pivotY);
    if (o->fd8 != 0) {
        Mtx43_Concat((s32)m, (s32)m, (s32)(o->fd8 + 0x124));
    }
    for (i = 0; i < 4; i++) {
        Mtx43_TransformVec4(&v[i], m, &v[i]);
        v[i].x >>= 12;
        v[i].y >>= 12;
    }
    ((s32 *)&out->corners)[0] = v[0].x;
    ((s32 *)&out->corners)[1] = v[0].y;
    ((s32 *)&out->corners)[2] = v[1].x;
    ((s32 *)&out->corners)[3] = v[1].y;
    ((s32 *)&out->corners)[4] = v[2].x;
    ((s32 *)&out->corners)[5] = v[2].y;
    ((s32 *)&out->corners)[6] = v[3].x;
    ((s32 *)&out->corners)[7] = v[3].y;
    out->isVisible = o->b0;
    out->layer = info->layer;
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiGouraudRect_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x154);
}

void UiObject_SetScene(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xe8) = p1;
}

void UiObject_ReplaceFont(void) {
}

s32 UiObject_GetHeight(void) {
    return 0;
}

s32 UiObject_GetWidth(void) {
    return 0;
}

s32 UiGouraudRect_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x154) + 0x1c);
}

s32 UiGouraudRect_dtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    return (s32)p0;
}

s32 UiGouraudRect_deletingDtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

