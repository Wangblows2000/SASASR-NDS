#include <nitro/types.h>
#include "game/Entities/Firework.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Model/Model.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Texture/Texture.h"
#include "game/Entities/Entity.h"
#include "game/HUD/Hud.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_g3.h"
#include "libs/NitroSDK/gx/gx_g3c.h"
#include "libs/NitroSDK/mi/mi_dma_gxcommand.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/g3d/gecom.h"

typedef struct UnkCnt_0200fa28 UnkCnt_0200fa28;
typedef struct UnkDma_0200fa28 UnkDma_0200fa28;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_020051b0_Obj UnkStruct_020051b0_Obj;
typedef struct UnkStruct_027e011c_0200fa28 UnkStruct_027e011c_0200fa28;

struct UnkStruct_027e011c_0200fa28 {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
};

struct UnkCnt_0200fa28 {
    u8 pad0[4];
    u32 f4;
};

struct UnkDma_0200fa28 {
    void *src;
    u8 pad4[4];
    u32 size;
};

void *_Znam(u32 size);

static inline void SetU(u32 *out, u32 v) {
    *out = v;
}

#pragma thumb on
FireworkQuad *FireworkQuad_ctor(FireworkQuad *self) {
    NameHash h;
    s32 none;
    s32 x;
    s32 y;
    s32 m1;
    s32 one;

    self->isVisible = 1;
    self->trackSection = -1;
    self->listIndex = -1;
    self->vtable = FireworkQuad_vtable;
    self->lightMode = 0;
    self->scale = 0x1000;
    self->layer = 1;
    self->position.x = 0;
    self->position.y = 0;
    self->position.z = 0;
    self->color = 0;
    self->alpha = 0;
    if (sFireworkResources.texture == NULL) {
        if (!(sFireworkTextureWidthGuard & 1)) {
            sFireworkTextureWidth = 8 << kFireworkTextureSizeS;
            sFireworkTextureWidthGuard |= 1;
        }
        if (!(sFireworkTextureHeightGuard & 1)) {
            sFireworkTextureHeight = 8 << kFireworkTextureSizeT;
            sFireworkTextureHeightGuard |= 1;
        }
        SetU((u32 *)&none, -1);
        h.hash = NameHash_FromString(&h, data_02103fe0);
        sFireworkResources.texture = ((Texture * (*)(NameHash, void *, s32, s32, s32))Texture_Load)(h, data_02103fe8, 6, 0, none);
        Texture_UploadTo(sFireworkResources.texture, 0, 0);
        sFireworkResources.displayList = _Znam(0x200);
        G3_BeginMakeDL((u8 *)&sFireworkResources.info, (s32)sFireworkResources.displayList, 0x200);
        G3C_TexImageParam(&sFireworkResources.info, 6, 1, kFireworkTextureSizeS, kFireworkTextureSizeT, 0, 0, 0, sFireworkResources.texture->texAddr);
        G3C_TexPlttBase((s32)&sFireworkResources.info, sFireworkResources.texture->plttAddr, 6);
        G3C_Begin((s32)&sFireworkResources.info, 1);
        G3C_TexCoord(&sFireworkResources.info, 0, 0);
        m1 = -0x1000;
        G3C_Vtx10(&sFireworkResources.info, m1, m1, 0);
        x = sFireworkTextureWidth << 12;
        G3C_TexCoord(&sFireworkResources.info, x, 0);
        one = 0x1000;
        G3C_VtxXY(&sFireworkResources.info, one, m1);
        y = sFireworkTextureHeight << 12;
        G3C_TexCoord(&sFireworkResources.info, x, y);
        G3C_VtxXY(&sFireworkResources.info, one, one);
        G3C_TexCoord(&sFireworkResources.info, 0, y);
        G3C_VtxXY(&sFireworkResources.info, m1, one);
        G3C_End((s32)&sFireworkResources.info);
        sFireworkResources.displayListSize = G3_EndMakeDL(&sFireworkResources.info);
        DC_FlushRange(sFireworkResources.info.bottom, sFireworkResources.displayListSize);
    }
    return self;
}

s32 FireworkQuad_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 FireworkQuad_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 _ZdaPv();

void FireworkQuad_FreeResources(void) {
    if (*(u32 *)((u8 *)((u8 *)&sFireworkResources) + 0x4) != 0) {
        _ZdaPv(*(u32 *)((u8 *)&sFireworkResources));
        s32 t0 = *(u32 *)((u8 *)((u8 *)&sFireworkResources) + 0x4);
        if (t0 != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)*(u32 *)((u8 *)&gAssetCache), (UnkStruct_020051b0_Obj *)t0);
        }
        *(u32 *)((u8 *)((u8 *)&sFireworkResources) + 0x4) = 0;
    }
}

#pragma thumb reset

static inline void Set(u32 *d, u32 v)
{
    *d = v;
}

static inline void PolyAttr(s32 light, s32 mode, s32 cull, s32 id, s32 alpha, s32 misc)
{
    *(vu32 *)0x040004a4 = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16);
}

#pragma thumb on
void FireworkQuad_Draw(FireworkQuad *o)
{
    if (o->alpha != 0) {
        VecFx32 s;
        s32 sc = o->scale;
        Set((u32 *)&s.x, sc);
        Set((u32 *)&s.y, sc);
        Set((u32 *)&s.z, sc);
        (*(UnkStruct_027e011c_0200fa28 *)&data_027e011c).f38 = s.x >> 3;
        (*(UnkStruct_027e011c_0200fa28 *)&data_027e011c).f3c = s.y >> 3;
        (*(UnkStruct_027e011c_0200fa28 *)&data_027e011c).f40 = s.z >> 3;
        MI_Copy36B(((u8 *)&gCameraBasis), data_027e0124);
        {
            VecFx32 *p = &o->position;
            s32 y = p->y;
            s32 z = p->z;
            (*(UnkStruct_027e011c_0200fa28 *)&data_027e011c).f2c = o->position.x >> 3;
            (*(UnkStruct_027e011c_0200fa28 *)&data_027e011c).f30 = y >> 3;
            (*(UnkStruct_027e011c_0200fa28 *)&data_027e011c).f34 = z >> 3;
        }
        G3dState_Flush();
        NNS_G3dGeFlushBuffer();
        {
            s32 alpha = o->alpha;
            UnkCnt_0200fa28 *c = (UnkCnt_0200fa28 *)gDisplay;
            u32 n = c->f4 + 1;
            c->f4 = n;
            PolyAttr(0, 0, 3, n % 63, alpha, 0x8000);
        }
        *(vu32 *)0x040004c4 = 0x8000;
        *(vu32 *)0x040004c0 = 0x8000 | o->color;
        MI_SendGXCommand((*(u32 *)GXi_DmaId), (*(UnkDma_0200fa28 *)&sFireworkResources).src, (*(UnkDma_0200fa28 *)&sFireworkResources).size);
    }
}

s32 Firework_dtor(s32 p0) {
    ((s32 (*)())Entity_dtorBase)();
    return (s32)p0;
}

s32 Firework_deletingDtor(s32 p0) {
    ((s32 (*)())Entity_dtorBase)();
    _ZdlPv(p0);
    return (s32)p0;
}

s32 _Znwm();

s32 Firework_Init(u8 *p0) {
    ((s32 (*)())Entity_Init)();
    s32 t0 = _Znwm(0x28);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = ((s32 (*)())FireworkQuad_ctor)(t0, v1);
        v1 = t2;
    }
    *(u32 *)((u8 *)p0 + 0x68) = v1;
    RenderList_Add(*(u32 *)((u8 *)&gRenderList), (u8 *)v1, 1);
    return 1;
}

#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#define COL_R(c) (((c) & 0x1f) << 12)
#define COL_G(c) ((((c) & 0x3e0) >> 5) << 12)
#define COL_B(c) ((((c) & 0x7c00) >> 10) << 12)

static inline fx32 FxMul_0200fb14(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline fx32 FxMulL_0200fb14(s64 a, s64 b)
{
    return (fx32)(((u64)a * (u64)b + 0x800ULL) >> 12);
}

static inline void ScaleColor_0200fb14(VecFx32 *v, u16 c, s64 k)
{
    ((fx32 *)v)[0] = FxMulL_0200fb14(COL_R(c), k);
    ((fx32 *)v)[1] = FxMulL_0200fb14(COL_G(c), k);
    ((fx32 *)v)[2] = FxMulL_0200fb14(COL_B(c), k);
}

#pragma thumb on
#pragma opt_propagation off
void Firework_Update(UnkObj_0200fb14 *o)
{
    u16 col;
    s32 a;
    s32 scale;

    if (o->life != 0) {
        o->scale += o->scaleVel;
        o->life = *(volatile s32 *)&o->life - o->decay;
        if (o->life <= kFireworkConstants.min) {
            o->life = 0;
            o->timer = Rand32_w13(&gRandom, 0x14) + 0x14;
        }
    } else if (--o->timer == 0) {
        UnkTab_0200fb14 tab;
        o->life = Rand32_w13(&gRandom, 0x1800) + 0x2000;
        o->decay = Rand32_w13(&gRandom, 0x52) + 0x52;
        o->scale = 0;
        o->scaleVel = Rand32_w13(&gRandom, 0x800) + 0x2800;
        tab = kFireworkColors;
        o->c0 = tab.c[Rand32_w13(&gRandom, 8)];
        o->c1 = tab.c[Rand32_w13(&gRandom, 8)];
    }
    if (o->life < kFireworkConstants.fc) {
        VecFx32 v1;
        fx32 z, y, x;
        s32 t, r, g, b;
        u16 c = o->c0;
        s64 inv; /* 64-bit: decides which values CW spills */

        r = COL_R(c);
        g = COL_G(c);
        b = COL_B(c);
        t = o->life >> 1;
        x = FxMul_0200fb14(r, t);
        y = FxMul_0200fb14(g, t);
        z = FxMul_0200fb14(b, t);
        inv = 0x1000 - t;
        ScaleColor_0200fb14(&v1, o->c1, inv);
        {
            fx32 cx = x + v1.x, cy = y + v1.y, cz = z + v1.z;
            col = (u16)((cx >> 12) | ((cy >> 12) << 5) | ((cz >> 12) << 10));
        }
    } else {
        col = o->c0;
    }
    scale = o->scale;
    a = (o->life * kFireworkConstants.f8) >> 12;
    a = (a <= 0x1f) ? (o->life * kFireworkConstants.f4) >> 12 : 0x1f;
    {
        FireworkQuad *p = o->out;
        p->position.x = o->pos.x;
        p->position.y = o->pos.y;
        p->position.z = o->pos.z;
        p->color = col;
        p->alpha = a;
        p->scale = scale;
    }
}
#pragma opt_propagation reset

void Firework_GetTypeHash(u8 *p0) {
    if ((*(u32 *)sFireworkTypeHashGuard & 1) == 0) {
        s32 t0 = NameHash_FromString(sFireworkTypeHash, data_02103f70);
        *(u32 *)sFireworkTypeHash = t0;
        *(u32 *)sFireworkTypeHashGuard = (*(u32 *)sFireworkTypeHashGuard | 1);
    }
    *(u32 *)p0 = *(u32 *)sFireworkTypeHash;
}

#pragma thumb reset

