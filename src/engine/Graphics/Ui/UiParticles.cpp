// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiParticles.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiParticlePool.h"
#include "engine/Graphics/Ui/UiPointer.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Graphics/Ui/types.h"

typedef struct UnkRes_02064478 UnkRes_02064478;
typedef struct UnkRes_020644e4 UnkRes_020644e4;
typedef struct UnkRes_02064550 UnkRes_02064550;

struct UnkRes_020644e4 {
    u32 f0;
    s32 f4;
};

struct UnkRes_02064478 {
    u32 f0;
    s32 f4;
};

struct UnkRes_02064550 {
    u32 f0;
    s32 f4;
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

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

struct UnkStruct_020642c0 {
    W20_VTABLE
    u8 pad4[0xcc];
    UnkDef_020642c0 *fd0;
    void *fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    void *fe4;
    u8 pade8[0x180 - 0xe8];
    UiParticlesDef *f180;
    u8 pad184[4];
    void *f188;
};

extern "C" UnkStruct_020642c0 *UiParticles_ctor(UnkStruct_020642c0 *p, UnkDef_020642c0 *def) {
    UiObject_ctor((u8 *)p);
    *(u8 **)p = UiParticles_vtable;
    p->fdc = def->fc;
    p->fd0 = def;
    p->f180 = def->f8;
    p->f180->track = (UiKeyframeTrack *)UiKeyframeBank_FindTrack((UiKeyframeBank *)(def->fc + 0x2ac), p->f180->trackKey);
    p->fd4 = p->f180->track;
    p->f180->pointer = (UiPointer *)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), p->f180->pointerKey);
    p->fe4 = p->f180->pointer;
    p->v34();
    if (p->fdc != 0) {
        void *r = UiTextureList_FindTexture((UnkStruct_020675b8 *)gUiTextures, p->f180->textureKey);
        void *o = _Znwm(0x30);
        if (o != 0) {
            o = (void *)UiParticlePool_ctor((u8 *)o, p->f180->maxParticles, (s32)r);
        }
        p->f188 = o;
    }
    p->v20();
    return p;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiParticles_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiParticles_vtable;
    ((s32 (*)(...))UiObject_RemoveFromUpdateList)(p0, UiParticles_vtable);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x188);
    if (t0 != 0) {
        UiParticlePool_dtor((u8 *)t0);
        _ZdlPv((void *)t0);
    }
    UiObject_dtorBase((UiObject *)p0);
    return (s32)p0;
}

s32 UiParticles_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiParticles_vtable;
    ((s32 (*)(...))UiObject_RemoveFromUpdateList)(p0, UiParticles_vtable);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x188);
    if (t0 != 0) {
        UiParticlePool_dtor((u8 *)t0);
        _ZdlPv((void *)t0);
    }
    UiObject_dtorBase((UiObject *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

void UiParticles_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x8);
    if (t0 != 0) {
        s32 t1 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x18) = t1;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x18);
    }
}

s32 UiParticles_Draw(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        if (((u32)(*(u8 *)(t0 + 0xce) << 0x1f) >> 0x1f) == 0) {
            return 0;
        }
    }
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1f) >> 0x1f) != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 UiParticles_GetSize(void) {
    return 0x18c;
}

void UiParticles_Update(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiParticles_ApplyAnimFrame(W20Obj *p) {
    ((void (*)(void *, void *, void *, s32, u32, u8))UiKeyframeTrack_EvaluateParticle)(p->fd4, p->f30, (u8 *)p + 0x11c, p->f68, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" BOOL UiParticles_PlayAnimTo(W20Obj *p, s32 a, s32 b) {
    UnkRes_02064478 *x = ((UnkRes_02064478 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframeByFrame)(p->fd4, p->f68);
    UnkRes_02064478 *y = ((UnkRes_02064478 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframeByFrame)(p->fd4, p->f68);
    UnkRes_02064478 *z = ((UnkRes_02064478 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframe)(p->fd4, a);
    if (x == 0 || y == 0 || z == 0) {
        p->v34();
        return FALSE;
    }
    p->fc2 = 1;
    p->v04(x->f4, y->f4, z->f4, b, 1, 1);
    return TRUE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" BOOL UiParticles_PlayAnim(W20Obj *p, s32 a, s32 b, s32 c, u8 d, s32 e) {
    UnkRes_020644e4 *x = ((UnkRes_020644e4 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframe)(p->fd4, a);
    UnkRes_020644e4 *y = ((UnkRes_020644e4 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframe)(p->fd4, b);
    UnkRes_020644e4 *z = ((UnkRes_020644e4 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframe)(p->fd4, c);
    if (x == 0 || y == 0 || z == 0) {
        p->v34();
        return FALSE;
    }
    p->fc2 = e;
    p->v04(x->f4, y->f4, z->f4, d, e, 1);
    return TRUE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" BOOL UiParticles_SampleAnimAtLabel(W20Obj *p, s32 a, s32 b) {
    u8 buf[0x64];
    UnkRes_02064550 *r = ((UnkRes_02064550 * (*)(void *, s32))UiKeyframeTrack_FindParticleKeyframe)(p->fd4, b);
    if (r == 0) {
        return FALSE;
    }
    ((void (*)(void *, s32, void *, s32, u32, u8))UiKeyframeTrack_EvaluateParticle)(p->fd4, a, buf, r->f4, p->f58, p->fcf);
    p->fcc = p->f4e;
    return TRUE;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiParticles_RemoveFromUpdateList(void) {
}

s32 UiParticles_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x28);
}

s32 UiParticles_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x180);
}

#pragma thumb reset

