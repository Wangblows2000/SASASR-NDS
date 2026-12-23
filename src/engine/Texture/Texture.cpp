// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Texture/Texture.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Items/Projectile.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/gx/gx_load3d.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/std/std_string.h"
#include "libs/NitroSystem/g3d/gecom.h"

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

UnkStruct_0203a4f8 *Texture_Load(NameHash a, u32 b, u32 c, u32 d, u32 e) {
    NameHash key;
    key.hash = e;
    return Texture_LoadEx(a, (const char *)b, c, -1, -1, d, key);
}

extern "C" {

static inline NameHash MakeHash(NameHash *t, const char *s)
{
    t->hash = NameHash_FromString(t, (const s8 *)s);
    return *t;
}

UnkStruct_0203a4f8 *Texture_LoadEx(NameHash hash, const char *name, s32 a2, s32 a3, s32 a4, u8 a5, NameHash key)
{
    NameHash h;
    char buf[0x100];
    UnkStruct_0203a4f8 *p;

    h = MakeHash(&h, name);
    if (key.hash == (u32)-1) {
        key.hash = hash.hash + h.hash;
    }
    p = (UnkStruct_0203a4f8 *)AssetCache_Find((UnkStruct_02005138 *)gAssetCache, key);
    if (p != NULL) {
        return p;
    }
    p = (UnkStruct_0203a4f8 *)_Znwm(sizeof(UnkStruct_0203a4f8) + 8);
    if (p != NULL) {
        p->key = key.hash;
        p->f8 = 0;
        p->vtbl = Texture_vtable;
        p->fc = 0;
        p->f10 = -1;
        p->f14 = -1;
        p->f18 = -1;
        p->f1c = -1;
        p->f20 = -1;
        p->f24.hash = -1;
        p->f28.hash = -1;
        p->f2c.hash = -1;
    }
    p->f20 = hash.hash;
    STD_CopyString(buf, name);
    STD_ConcatenateString((s32)buf, (s32)data_02107c20);
    p->f24.hash = NameHash_FromString(&p->f24, (const s8 *)buf);
    STD_CopyString(buf, name);
    STD_ConcatenateString((s32)buf, (s32)data_02107c28);
    p->f2c.hash = NameHash_FromString(&p->f2c, (const s8 *)buf);
    STD_CopyString(buf, name);
    STD_ConcatenateString((s32)buf, (s32)data_02107c34);
    p->f28.hash = NameHash_FromString(&p->f28, (const s8 *)buf);
    p->f30 = a5;
    p->f18 = -1;
    p->f1c = -1;
    p->fc = a2;
    p->f10 = a3;
    p->f14 = a4;
    if (a5) {
        ResourceManager_GetResource(gResourceManager, hash, p->f24);
        if (p->fc != 7) {
            ResourceManager_GetResource(gResourceManager, hash, p->f2c);
        }
        if (p->fc == 5) {
            ResourceManager_GetResource(gResourceManager, hash, p->f28);
        }
    }
    AssetCache_Add((UnkStruct_020050b4 *)gAssetCache, (ModelData *)p);
    return p;
}

}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

Texture *Texture_dtor(Texture *self) {
    self->unk_0 = Texture_vtable;
    if (self->texAddr != -1) {
        self->texAddr = -1;
        self->plttAddr = -1;
    }
    if (self->keepLoaded) {
        ResourceManager_ReleaseResource(gResourceManager, self->package, self->texelName);
        if (self->format != 7) ResourceManager_ReleaseResource(gResourceManager, self->package, self->paletteName);
        if (self->format == 5) ResourceManager_ReleaseResource(gResourceManager, self->package, self->indexName);
    }
    return self;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

Texture *Texture_deletingDtor(Texture *self) {
    self->unk_0 = Texture_vtable;
    if (self->texAddr != -1) {
        self->texAddr = -1;
        self->plttAddr = -1;
    }
    if (self->keepLoaded) {
        ResourceManager_ReleaseResource(gResourceManager, self->package, self->texelName);
        if (self->format != 7) ResourceManager_ReleaseResource(gResourceManager, self->package, self->paletteName);
        if (self->format == 5) ResourceManager_ReleaseResource(gResourceManager, self->package, self->indexName);
    }
    _ZdlPv(self);
    return self;
}

static inline void Load_0203a720(Texture *p, void **data, u32 *size)
{
    u32 addr;
    const void *tex;
    const void *idx;
    u32 texKey;
    u32 idxSize;
    u32 plttKey;
    const void *pltt;
    pltt = data[2];
    plttKey = p->plttKey;
    idxSize = size[1];
    texKey = p->texKey;
    idx = data[1];
    tex = data[0];

    GX_BeginLoadTex();
    addr = (texKey & 0xffff) << 3;
    GX_LoadTex(tex, addr, ((texKey & 0x7fff0000) >> 16) << 4);
    if (p->format == 5) {
        GX_LoadTex(idx, 0x20000 + ((addr & 0x1ffff) >> 1) + ((addr & 0x40000) >> 2), idxSize);
    }
    GX_EndLoadTex();
    if (p->format != 7) {
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(pltt, (plttKey & 0xffff) << 3, ((plttKey & 0xffff0000) >> 16) << 3);
        GX_EndLoadTexPltt();
    }
}

static inline void Alloc_0203a720(Texture *p, u32 texSize, u32 plttSize, u32 texKey, u32 plttKey)
{
    if (texKey == 0) {
        p->texKey = (*NNS_GfdDefaultFuncAllocTexVram)(texSize, p->format == 5 ? TRUE : FALSE, FALSE);
    } else {
        p->texKey = texKey;
    }
    p->texAddr = (p->texKey & 0xffff) << 3;
    if (p->format != 7) {
        if (plttKey == 0) {
            p->plttKey = (*NNS_GfdDefaultFuncAllocPlttVram)(plttSize, FALSE, FALSE);
        } else {
            p->plttKey = plttKey;
        }
        p->plttAddr = (p->plttKey & 0xffff) << 3;
    }
}

static inline void Upload_0203a720(Texture *p, u32 texKey, u32 plttKey)
{
    u32 size[3];
    void *data[3];

    gHeapUseTemp = 1;
    NNS_G3dGeFlushBuffer();
    Texture_GetData(p, &data[0], &size[0], &data[1], &size[1], &data[2], &size[2]);
    Alloc_0203a720(p, size[0], size[2], texKey, plttKey);
    Load_0203a720(p, data, size);
    if (p->format != 7) {
        ResourceManager_ReleaseResource(gResourceManager, p->package, p->paletteName);
    }
    if (p->format == 5) {
        ResourceManager_ReleaseResource(gResourceManager, p->package, p->indexName);
    }
    ResourceManager_ReleaseResource(gResourceManager, p->package, p->texelName);
    gHeapUseTemp = 0;
}

void Texture_Upload(Texture *p)
{
    if (p->texAddr == (u32)-1) {
        Upload_0203a720(p, 0, 0);
    }
}

static inline void Load_0203a870(Texture *p, const void *tex, u32 texKey, const void *idx, u32 idxSize, const void *pltt, u32 plttKey)
{
    u32 addr;

    GX_BeginLoadTex();
    addr = (texKey & 0xffff) << 3;
    GX_LoadTex(tex, addr, ((texKey & 0x7fff0000) >> 16) << 4);
    if (p->format == 5) {
        GX_LoadTex(idx, 0x20000 + ((addr & 0x1ffff) >> 1) + ((addr & 0x40000) >> 2), idxSize);
    }
    GX_EndLoadTex();
    if (p->format != 7) {
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(pltt, (plttKey & 0xffff) << 3, ((plttKey & 0xffff0000) >> 16) << 3);
        GX_EndLoadTexPltt();
    }
}

static inline void Alloc_0203a870(Texture *p, u32 texSize, u32 plttSize, u32 texKey, u32 plttKey)
{
    if (texKey == 0) {
        p->texKey = (*NNS_GfdDefaultFuncAllocTexVram)(texSize, p->format == 5 ? TRUE : FALSE, FALSE);
    } else {
        p->texKey = texKey;
    }
    p->texAddr = (p->texKey & 0xffff) << 3;
    if (p->format != 7) {
        if (plttKey == 0) {
            p->plttKey = (*NNS_GfdDefaultFuncAllocPlttVram)(plttSize, FALSE, FALSE);
        } else {
            p->plttKey = plttKey;
        }
        p->plttAddr = (p->plttKey & 0xffff) << 3;
    }
}

void Texture_UploadTo(Texture *p, u32 texKey, u32 plttKey)
{
    u32 texSize;
    u32 idxSize;
    u32 plttSize;
    void *tex;
    void *idx;
    void *pltt;

    gHeapUseTemp = 1;
    NNS_G3dGeFlushBuffer();
    Texture_GetData(p, &tex, &texSize, &idx, &idxSize, &pltt, &plttSize);
    Alloc_0203a870(p, texSize, plttSize, texKey, plttKey);
    Load_0203a870(p, tex, p->texKey, idx, idxSize, pltt, p->plttKey);
    if (p->format != 7) {
        ResourceManager_ReleaseResource(gResourceManager, p->package, p->paletteName);
    }
    if (p->format == 5) {
        ResourceManager_ReleaseResource(gResourceManager, p->package, p->indexName);
    }
    ResourceManager_ReleaseResource(gResourceManager, p->package, p->texelName);
    gHeapUseTemp = 0;
}

void Texture_GetDataSizes(u32 fmt, s32 w, s32 h, s32 *size, s32 *palSize) {
    s32 bpp;
    switch (fmt) {
    case 1:
        *palSize = 0x40;
        bpp = 8;
        break;
    case 2:
        *palSize = 8;
        bpp = 2;
        break;
    case 3:
        *palSize = 0x20;
        bpp = 4;
        break;
    case 4:
        *palSize = 0x200;
        bpp = 8;
        break;
    case 6:
        *palSize = 0x10;
        bpp = 8;
        break;
    case 7:
        *palSize = 0;
        bpp = 16;
        break;
    case 0:
    case 5:
    default:
        bpp = 8;
        break;
    }
    *size = (8 << w) * (8 << h) * bpp / 8;
}

void Texture_GetData(Texture *p, void **tex, u32 *texSize, void **idx, u32 *idxSize, void **pltt, u32 *plttSize)
{
    *texSize = ResourceManager_GetFileSize(gResourceManager, p->package, p->texelName);
    *tex = ResourceManager_GetResource(gResourceManager, p->package, p->texelName);
    DC_FlushRange(*tex, *texSize);
    if (p->format == 5) {
        *idxSize = ResourceManager_GetFileSize(gResourceManager, p->package, p->indexName);
        *idx = ResourceManager_GetResource(gResourceManager, p->package, p->indexName);
        DC_FlushRange(*idx, *idxSize);
    } else {
        *idxSize = 0;
        *idx = NULL;
    }
    if (p->format != 7) {
        *plttSize = ResourceManager_GetFileSize(gResourceManager, p->package, p->paletteName);
        *pltt = ResourceManager_GetResource(gResourceManager, p->package, p->paletteName);
        DC_FlushRange(*pltt, *plttSize);
    } else {
        *plttSize = 0;
        *pltt = NULL;
    }
}

#pragma thumb reset

