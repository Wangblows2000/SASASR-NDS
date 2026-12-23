// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiPointer.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Math/UiMath.h"

typedef struct UnkInfo_02066f94 UnkInfo_02066f94;
typedef struct UnkPoint_02066f94 UnkPoint_02066f94;
typedef struct UnkRectRef_02066f94 UnkRectRef_02066f94;
typedef struct UnkRect_02066f94 UnkRect_02066f94;
typedef struct UnkVec_02066f94 UnkVec_02066f94;
typedef struct UnkXform_02066f94 UnkXform_02066f94;

struct UnkRect_02066f94 {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
};

struct UnkInfo_02066f94 {
    u32 f0;
    UnkRect_02066f94 *f4;
    u32 f8;
    s32 fc;
    s32 f10;
};

struct UnkXform_02066f94 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
};

struct UnkVec_02066f94 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
};

struct UnkPoint_02066f94 {
    s32 x;
    s32 y;
};

struct UnkRectRef_02066f94 {
    UnkRect_02066f94 *p;
};

extern "C" void _ZdlPv(void *p);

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
struct UnkObj_02066f08 {
    W20_VTABLE
    u8 pad4[0x2c];
    u8 f30[0xd0 - 0x30];
    UnkArg_02066f08 *fd0;
    u32 fd4;
    u8 padd8[0x15c - 0xd8];
    UnkRec_02066f08 *f15c;
};
#pragma thumb on
extern "C" UnkObj_02066f08 *UiPointer_ctor(UnkObj_02066f08 *o, UnkArg_02066f08 *a) {
    UiObject_ctor((u8 *)o);
    *(void **)o = UiPointer_vtable;
    o->fd0 = a;
    o->f15c = a->f8;
    o->f15c->f4 = (u32)UiKeyframeBank_FindTrack((UiKeyframeBank *)(a->fc + 0x2ac), o->f15c->f0);
    o->fd4 = o->f15c->f4;
    UiKeyframe_Copy((UiKeyframe *)o->f30, (const UiKeyframe *)UiKeyframeTrack_GetKeyframe((u8 *)o->fd4, 0));
    UiObject_InitState((UnkStruct_020632c8 *)o, a);
    o->v34();
    return o;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiPointer_dtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    return (s32)p0;
}

s32 UiPointer_deletingDtor(s32 p0) {
    ((s32 (*)(...))UiObject_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 UiPointer_Draw(void) {
    return 1;
}

s32 UiPointer_GetSize(void) {
    return 0x160;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkObj_02066f94 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    UnkXform_02066f94 f30;
    u8 pad4c[0x4e - 0x30 - sizeof(UnkXform_02066f94)];
    u16 f4e;
    u8 pad50[0xcc - 0x50];
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    UnkObj_02066f94 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkVec_02066f94 v[4];
};

extern "C" void Mtx43_TransformVec4(UnkVec_02066f94 *a, s32 *m, UnkVec_02066f94 *b);

#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_02066f94(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline s32 ToFx_02066f94(s32 v) {
    return (s32)(v > 0 ? 0.5f + (float)(v << 12) : (float)(v << 12) - 0.5f);
}

extern "C" BOOL UiPointer_ContainsPoint(UnkObj_02066f94 *o, s32 px, s32 py) {
    u32 i;
    UnkObj_02066f94 *parent;
    s32 w;
    s32 fy;
    UnkXform_02066f94 *x;
    s32 x0;
    s32 h;
    s32 fx;
    UnkPoint_02066f94 min;
    UnkPoint_02066f94 max;
    UnkRectRef_02066f94 r;

    /* dead stores and the struct locals fix the spill-slot order */
    max.x = 0;
    max.y = 0;
    parent = o->fd8;
    if (parent != 0 && !parent->b0) {
        return FALSE;
    }
    if (o->b0 && o->fcc != 0) {
        s32 x1;
        UnkInfo_02066f94 *info;
        s32 y0;
        s32 y1;
        s32 m[12];
        if (parent != 0) {
            if (parent->f4e == 0) {
                return FALSE;
            }
        } else if (o->f4e == 0) {
            return FALSE;
        }
        x = &o->f30;
        info = (UnkInfo_02066f94 *)o->v31();
        r.p = info->f4;
        w = FxMul_02066f94(info->fc << 8, x->f14);
        h = FxMul_02066f94(info->f10 * 0xc0, x->f18);
        x0 = -w;
        x1 = FxMul_02066f94(r.p->fc << 8, x->f14) - w;
        y0 = -h;
        y1 = FxMul_02066f94(r.p->f10 * 0xc0, x->f18) - h;
        o->v[0].x = x0;
        o->v[0].y = y0;
        o->v[0].z = 0x1000;
        o->v[0].w = 0x1000;
        o->v[1].x = x1;
        o->v[1].y = y0;
        o->v[1].z = 0x1000;
        o->v[1].w = 0x1000;
        o->v[2].x = x1;
        o->v[2].y = y1;
        o->v[2].z = 0x1000;
        o->v[2].w = 0x1000;
        o->v[3].x = x0;
        o->v[3].y = y1;
        o->v[3].z = 0x1000;
        o->v[3].w = 0x1000;
        UiRenderer_BuildMatrix(m, (UnkXform_02067c40 *)x, info->fc, info->f10);
        if (parent != 0) {
            ((void (*)(s32 *, s32 *, u8 *))Mtx43_Concat)(m, m, (u8 *)parent + 0x124);
        }
        for (i = 0; i < 4; i++) {
            Mtx43_TransformVec4(&o->v[i], m, &o->v[i]);
        }
    }
    o->v31();
    fx = ToFx_02066f94(px);
    fy = ToFx_02066f94(py);
    min.x = 0x4e20000;
    max.x = -0x4e20000;
    min.y = 0x4e20000;
    max.y = -0x4e20000;
    if (o->v[0].x < min.x) min.x = o->v[0].x;
    if (min.x > o->v[1].x) min.x = o->v[1].x;
    if (min.x > o->v[2].x) min.x = o->v[2].x;
    if (min.x > o->v[3].x) min.x = o->v[3].x;
    if (o->v[0].x > max.x) max.x = o->v[0].x;
    if (max.x < o->v[1].x) max.x = o->v[1].x;
    if (max.x < o->v[2].x) max.x = o->v[2].x;
    if (max.x < o->v[3].x) max.x = o->v[3].x;
    if (o->v[0].y < min.y) min.y = o->v[0].y;
    if (min.y > o->v[1].y) min.y = o->v[1].y;
    if (min.y > o->v[2].y) min.y = o->v[2].y;
    if (min.y > o->v[3].y) min.y = o->v[3].y;
    if (o->v[0].y > max.y) max.y = o->v[0].y;
    if (max.y < o->v[1].y) max.y = o->v[1].y;
    if (max.y < o->v[2].y) max.y = o->v[2].y;
    if (max.y < o->v[3].y) max.y = o->v[3].y;
    if (fx > min.x && fx < max.x && fy > min.y && fy < max.y) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiPointer_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x15c);
}

void UiPointer_AddToDrawList(void) {
}

void UiPointer_ResolveLinks(void) {
}

s32 UiPointer_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x15c) + 0x8);
}

#pragma thumb reset

