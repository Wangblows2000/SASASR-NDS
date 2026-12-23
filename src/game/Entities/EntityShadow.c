#include <nitro/types.h>
#include "game/Entities/EntityShadow.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Model/Model.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Texture/Texture.h"
#include "game/HUD/Hud.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/gx/gx_g3.h"
#include "libs/NitroSDK/gx/gx_g3c.h"
#include "libs/NitroSDK/mi/mi_dma_gxcommand.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/g3d/gecom.h"

typedef struct UnkCnt_0203c608 UnkCnt_0203c608;
typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;
typedef struct UnkStruct_021151c8_0203c608 UnkStruct_021151c8_0203c608;
typedef struct UnkStruct_021151c8_EntityShadow_FreeResources UnkStruct_021151c8_EntityShadow_FreeResources;
typedef struct UnkStruct_021151c8_EntityShadow_LoadResources UnkStruct_021151c8_EntityShadow_LoadResources;
typedef struct UnkStruct_027e011c_0203c608 UnkStruct_027e011c_0203c608;

struct UnkStruct_027e011c_0203c608 {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
};

struct UnkCnt_0203c608 {
    u8 pad0[4];
    u32 f4;
};

struct UnkStruct_021151c8_0203c608 {
    u8 pad0[4];
    s32 f4;
    s32 f8;
};

struct UnkStruct_021151c8_EntityShadow_FreeResources {
    void *f0;
    u32 f4;
    void *f8;
};

struct UnkStruct_021151c8_EntityShadow_LoadResources {
    Texture *tex;  /* 0x00 */
    u32 dlSize;         /* 0x04 */
    u32 *buf;           /* 0x08 */
    u8 *curCmd;         /* 0x0c */
    u32 *curParam;      /* 0x10 */
    u32 *bottom;        /* 0x14 */
};

#pragma thumb on

UnkStruct_0203c468 *EntityShadow_ctor(UnkStruct_0203c468 *p) {
    p->f4 = 1;
    p->f8 = -1;
    p->fc = -1;
    p->fe = 0;
    p->vt = EntityShadow_vtable;
    p->ff = 1;
    p->f4c = 0x800;
    p->f50 = 0x1c;
    MTX_Identity33_(p->f28);
    return p;
}

s32 EntityShadow_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 EntityShadow_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

void *_Znam(u32 size);

#pragma thumb on

void EntityShadow_LoadResources(void)
{
    NameHash h;
    s32 id;

    *(s32 *)&id = -1;   /* address-taken: keeps its (dead) stack slot */
    h.hash = NameHash_FromString(&h, data_02107efc);
    (*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).tex = ((Texture * (*)(NameHash, const char *, u32, u32, u32))Texture_Load)(h, data_02107f04, 6, 0, id);
    Texture_UploadTo((*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).tex, 0, 0);
    (*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).buf = _Znam(0x200);
    G3_BeginMakeDL(sShadowDisplayListInfo, (s32)(*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).buf, 0x200);
    G3C_TexImageParam((GXDLInfo *)sShadowDisplayListInfo, 6, 1, 2, 2, 0, 0, 0, (*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).tex->texAddr);
    G3C_TexPlttBase((s32)sShadowDisplayListInfo, (*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).tex->plttAddr, 6);
    G3C_Begin((s32)sShadowDisplayListInfo, 1);
    G3C_TexCoord((GXDLInfo *)sShadowDisplayListInfo, 0, 0);
    G3C_Vtx10((GXDLInfo *)sShadowDisplayListInfo, -0x1000, 0x80, -0x1000);
    G3C_TexCoord((GXDLInfo *)sShadowDisplayListInfo, 0x20000, 0);
    G3C_VtxXZ((GXDLInfo *)sShadowDisplayListInfo, 0x1000, -0x1000);
    G3C_TexCoord((GXDLInfo *)sShadowDisplayListInfo, 0x20000, 0x20000);
    G3C_VtxXZ((GXDLInfo *)sShadowDisplayListInfo, 0x1000, 0x1000);
    G3C_TexCoord((GXDLInfo *)sShadowDisplayListInfo, 0, 0x20000);
    G3C_VtxXZ((GXDLInfo *)sShadowDisplayListInfo, -0x1000, 0x1000);
    G3C_End((s32)sShadowDisplayListInfo);
    (*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).dlSize = G3_EndMakeDL((GXDLInfo *)sShadowDisplayListInfo);
    DC_FlushRange((*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).bottom, (*(UnkStruct_021151c8_EntityShadow_LoadResources *)&sShadowResources).dlSize);
}

void _ZdaPv(void *p);

void EntityShadow_FreeResources(void) {
    if ((*(UnkStruct_021151c8_EntityShadow_FreeResources *)&sShadowResources).f0 != NULL) {
        AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, (*(UnkStruct_021151c8_EntityShadow_FreeResources *)&sShadowResources).f0);
    }
    if ((*(UnkStruct_021151c8_EntityShadow_FreeResources *)&sShadowResources).f8 != NULL) {
        _ZdaPv((*(UnkStruct_021151c8_EntityShadow_FreeResources *)&sShadowResources).f8);
        (*(UnkStruct_021151c8_EntityShadow_FreeResources *)&sShadowResources).f8 = NULL;
    }
}

static inline void setA(VecFx32 *v) {
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    (*(UnkStruct_027e011c_0203c608 *)&data_027e011c).f38 = x >> 3;
    (*(UnkStruct_027e011c_0203c608 *)&data_027e011c).f3c = y >> 3;
    (*(UnkStruct_027e011c_0203c608 *)&data_027e011c).f40 = z >> 3;
}

static inline void setB(VecFx32 *v) {
    s32 *a = (s32 *)v;
    s32 y = a[1], z = a[2], x = a[0];
    (*(UnkStruct_027e011c_0203c608 *)&data_027e011c).f2c = x >> 3;
    (*(UnkStruct_027e011c_0203c608 *)&data_027e011c).f30 = y >> 3;
    (*(UnkStruct_027e011c_0203c608 *)&data_027e011c).f34 = z >> 3;
}

static inline void PolyAttr(int light, int polyMode, int cullMode, int polygonID, int alpha, int misc) {
    *(vu32 *)0x040004a4 = (u32)(light | (polyMode << 4) | (cullMode << 6) | misc | (polygonID << 24) | (alpha << 16));
}

void EntityShadow_Draw(EntityShadow *p) {
    u32 id;
    UnkCnt_0203c608 *c;
    u32 n;
    if (p->alpha != 0 && p->unk_4 != 0) {
        setA(&p->scale);
        MI_Copy36B(((u8 *)&p->rotation), data_027e0124);
        setB(&p->position);
        G3dState_Flush();
        NNS_G3dGeFlushBuffer();
        id = p->alpha;
        c = (UnkCnt_0203c608 *)gDisplay;
        n = c->f4 + 1;
        c->f4 = n;
        PolyAttr(0, 0, 3, n % 63, id, 0x8000);
        *(vu32 *)0x040004c4 = 0x8000;
        *(vu32 *)0x040004c0 = 0x8000 | p->colour;
        MI_SendGXCommand((u32)(*(void * *)GXi_DmaId), (const void *)(*(UnkStruct_021151c8_0203c608 *)&sShadowResources).f8, (*(UnkStruct_021151c8_0203c608 *)&sShadowResources).f4);
    }
}

s32 EntityShadow_GetBounds(u8 *p0, u8 *p1, u8 *p2, u8 *p3) {
    *(u32 *)p1 = *(u32 *)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x14);
    *(u32 *)((u8 *)p1 + 0x8) = *(u32 *)((u8 *)p0 + 0x18);
    *(u32 *)p2 = *(u32 *)((u8 *)p0 + 0x1c);
    *(u32 *)p3 = 0x29;
    return 1;
}

#pragma thumb reset

