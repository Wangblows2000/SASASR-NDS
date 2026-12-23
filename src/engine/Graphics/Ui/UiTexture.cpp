// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiPointer.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/UiScissor.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Math/UiMath.h"

typedef struct UnkRec_02066b20 UnkRec_02066b20;
typedef struct UnkRec_02066ca4 UnkRec_02066ca4;
typedef struct UnkSrc_02067d3c UnkSrc_02067d3c;
typedef struct UnkVec_02066b20 UnkVec_02066b20;
typedef struct UnkXform_02066b20 UnkXform_02066b20;
typedef struct W19Group_UiGroup_IsShownByAnim W19Group_UiGroup_IsShownByAnim;

struct UnkXform_02066b20 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
};

struct UnkRec_02066b20 {
    u8 pad0[0x30];
    s32 f30;
};

struct UnkVec_02066b20 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
};

struct UnkRec_02066ca4 {
    u32 f0;
    u8 pad4[0x10];
    UiTextureEntry *f14;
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
struct UnkObj_020668f4 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    UnkArg_020668f4 *fd0;
    u32 fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    u32 fe4;
    u8 pade8[0x11c - 0xe8];
    UiTextureDef *f11c;
    u8 f120;
    u8 f121;
    u16 f122;
};
#pragma thumb on
extern "C" UnkObj_020668f4 *UiTexture_ctor(UnkObj_020668f4 *o, UnkArg_020668f4 *a) {
    UiObject_ctor((u8 *)o);
    *(void **)o = UiTexture_vtable;
    o->fdc = a->fc;
    o->fd0 = a;
    o->f11c = a->f8;
    o->f11c->track = (UiKeyframeTrack *)UiKeyframeBank_FindTrack((UiKeyframeBank *)(a->fc + 0x2ac), o->f11c->trackKey);
    o->fd4 = (u32)o->f11c->track;
    o->f11c->pointer = (UiPointer *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->f11c->pointerKey);
    o->fe4 = (u32)o->f11c->pointer;
    o->b6 = gUiCreateScreen;
    o->f121 = 0;
    o->f120 = 0;
    o->f122 = 0;
    UiObject_InitState((UnkStruct_020632c8 *)o, a);
    o->v34();
    return o;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiTexture_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiTexture_vtable;
    ((s32 (*)(...))UiTexture_FreeVram)(p0, UiTexture_vtable);
    UiObject_dtorBase((UiObject *)p0);
    return (s32)p0;
}

s32 UiTexture_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiTexture_vtable;
    ((s32 (*)(...))UiTexture_FreeVram)(p0, UiTexture_vtable);
    UiObject_dtorBase((UiObject *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
extern "C" void UiTexture_ResolveLinks(UiTexture *o) {
    if (o->textureDef->scissorKey != 0) {
        o->textureDef->scissor = (UiScissor *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->textureDef->scissorKey);
        o->base.scissor = (UiObject *)o->textureDef->scissor;
    }
    o->textureDef->texture = (UiTextureEntry *)UiTextureList_FindTexture((UnkStruct_020675b8 *)gUiTextures, o->textureDef->textureKey);
    if (o->textureDef->pointerKey != 0) {
        o->textureDef->pointer = (UiPointer *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->textureDef->pointerKey);
        o->base.pointer = (UiObject *)o->textureDef->pointer;
    }
}
#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkObj_02066a2c {
    W20_VTABLE
    u8 pad4[0x2c];
    u8 f30[0xcc - 0x30];
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    u8 padd0[8];
    UnkObj_02066a2c *fd8;
    u8 paddc[0x122 - 0xdc];
    u16 f122;
    u8 f124[4];
};
#pragma thumb on
extern "C" BOOL UiTexture_Draw(UnkObj_02066a2c *o) {
    if (o->fd8 != 0) {
        if (!o->fd8->b0) {
            return FALSE;
        }
        if (!UiGroup_IsShownByAnim((W19Group_UiGroup_IsShownByAnim *)o->fd8)) {
            return FALSE;
        }
    }
    if (o->b0 && o->fcc != 0) {
        if (!o->b4 && o->f122 != 0) {
            UiDevice_CallDisplayList((s32)o->f124, o->f122, o->v32());
        } else {
            UiRenderer_DrawTexture((const UnkXform_02067d3c *)o->f30, (const UnkParent_02067d3c *)o->fd8, (UnkSrc_02067d3c *)o, (u32)o->f124, &o->f122);
        }
        o->b4 = 0;
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiTexture_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x30);
}

s32 UiTexture_GetSize(void) {
    return 0x194;
}

s32 UiTexture_SetTexture(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)(...))UiRenderer_HasTexture)(*(u32 *)((u8 *)p0 + 0xdc));
    if (t0 != 0) {
        *(u32 *)*(u32 *)((u8 *)p0 + 0x11c) = p1;
        s32 t1 = (s32)UiTextureList_FindTexture((UnkStruct_020675b8 *)gUiTextures, *(u32 *)*(u32 *)((u8 *)p0 + 0x11c));
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14) = t1;
        *(u8 *)((u8 *)p0 + 0xce) = (0x10 | *(u8 *)((u8 *)p0 + 0xce));
        return 1;
    }
    return 0;
}

void UiTexture_UpdateTransform(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkObj_02066b20 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    UnkXform_02066b20 f30;
    u8 pad[0xce - 0x30 - sizeof(UnkXform_02066b20)];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    u8 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkRec_02066b20 *f11c;
};
extern "C" void Mtx43_TransformVec4(UnkVec_02066b20 *a, s32 *m, UnkVec_02066b20 *b);
#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_02066b20(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

extern "C" void UiTexture_GetBounds(UnkObj_02066b20 *o, UnkOut_02066b20 *out) {
    UnkVec_02066b20 v[4];
    UiTextureDef *info;
    UnkXform_02066b20 *x;
    s32 x0;
    s32 x1;
    UiKeyframeTrack *r;
    s32 w;
    s32 h;
    s32 y0;
    s32 y1;
    info = (UiTextureDef *)o->v31();
    x = &o->f30;
    r = info->track;
    w = FxMul_02066b20(info->pivotX << 8, x->f14);
    h = FxMul_02066b20(info->pivotY * 0xc0, x->f18);
    x0 = -w;
    x1 = FxMul_02066b20(r->width << 8, x->f14) - w;
    y0 = -h;
    y1 = FxMul_02066b20(r->height * 0xc0, x->f18) - h;
    s32 m[12];
    s32 i;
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
    out->v[0] = v[0].x;
    out->v[1] = v[0].y;
    out->v[2] = v[1].x;
    out->v[3] = v[1].y;
    out->v[4] = v[2].x;
    out->v[5] = v[2].y;
    out->v[6] = v[3].x;
    out->v[7] = v[3].y;
    out->f20 = o->b0;
    out->f22 = o->f11c->f30;
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiTexture_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x11c);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkObj_02066ca4 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    u8 padd0[0xdc - 0xd0];
    void *fdc;
    u8 pade0[0x11c - 0xe0];
    UnkRec_02066ca4 *f11c;
    u8 f120;
};
#pragma thumb on
#pragma always_inline on
static inline void LoadPltt_02066ca4(UiTextureEntry *r, BOOL f) {
    u32 k;
    u32 addr;
    k = r->paletteVramKey = NNS_GfdDefaultFuncAllocPlttVram(r->paletteSize, FALSE, FALSE);
    addr = (k & 0xffff) << 3;
    ((void (*)(void *, u32, u32, u32, BOOL))UiVramQueue_AddPalette)(r->paletteData, addr, ((k & 0xffff0000) >> 16) << 3, k, f);
    r->paletteAddr = addr;
}

static inline void LoadTex_02066ca4(UiTextureEntry *r, BOOL f) {
    u32 k;
    u32 addr;
    k = r->textureVramKey = NNS_GfdDefaultFuncAllocTexVram(r->textureSize, FALSE, FALSE);
    addr = (k & 0xffff) << 3;
    ((void (*)(void *, u32, u32, u32, BOOL))UiVramQueue_AddTexture)(r->textureData, addr, ((k & 0x7fff0000) >> 16) << 4, k, f);
    r->textureAddr = addr;
}

extern "C" void UiTexture_SwapTexture(UnkObj_02066ca4 *o, u32 id, BOOL flag) {
    UiTextureEntry *r;
    if (flag) {
        UiTexture_FreeVram((s32)o);
    }
    if (o->f11c->f0 == id) {
        return;
    }
    if (!((BOOL (*)(void *, u32))UiRenderer_HasTexture)(o->fdc, id)) {
        return;
    }
    o->f11c->f0 = id;
    o->f11c->f14 = ((UiTextureEntry * (*)(void *, u32))UiTextureList_FindTexture)(gUiTextures, o->f11c->f0);
    o->b4 = 1;
    r = o->f11c->f14;
    if (r->paletteVramKey == 0) {
        LoadPltt_02066ca4(r, FALSE);
    }
    if (r->textureVramKey == 0) {
        LoadTex_02066ca4(r, FALSE);
    }
    o->f120 = 1;
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

