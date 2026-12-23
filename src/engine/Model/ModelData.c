#include <nitro/types.h>
#include "engine/Model/ModelData.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Math/Math.h"
#include "engine/Model/Model.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "engine/Texture/Texture.h"
#include "engine/Texture/TexturePack.h"
#include "game/Entities/EntityManager.h"
#include "game/Items/Projectile.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/gx/gx_g3c.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/std/std_string.h"
#include "libs/NitroSystem/g3d/gecom.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct Mtx33_020387c0 Mtx33_020387c0;

struct Mtx33_020387c0 {
    fx32 m[3][3];
};

#pragma thumb on

ModelData *ModelData_Load(NameHash a, u32 b, u32 c, NameHash d, u8 e, u8 f) {
    if (c != 0) {
        return ((ModelData *(*)(NameHash, u32, u32 *, BOOL, NameHash, u8, u8))ModelData_LoadEx)(a, b, &c, TRUE, d, e, f);
    } else {
        return ((ModelData *(*)(NameHash, u32, u32 *, BOOL, NameHash, u8, u8))ModelData_LoadEx)(a, b, 0, FALSE, d, e, f);
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Same layout as Vec; the cast to a second type keeps the locals in memory. */

static inline void Set_02038420(VecFx32 *d, s32 x, s32 y, s32 z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Shl_02038420(VecFx32 *d, const VecFx32 *a, s32 k)
{
    Set_02038420(d, a->x << k, a->y << k, a->z << k);
}

static inline void Add_02038420(VecFx32 *d, const VecFx32 *a, const VecFx32 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

void *_Znwm(u32 size);

static inline void Init_02038420(ModelData *o, Hash_02038420 d)
{
    (*(Hash_02038420 *)&o->unk_4) = d;
    o->unk_8 = 0;
    o->unk_0 = ModelData_vtable;
    o->lastAnimKey.hash = -1;
    o->lastTexAnimKey.hash = -1;
    (*(Hash_02038420 *)&o->package).v = -1;
    (*(Hash_02038420 *)&o->name).v = -1;
}

#pragma thumb on

ModelData *ModelData_LoadEx(Hash_02038420 a, const char *name, void **c, BOOL hasC, Hash_02038420 d, u8 e, u8 f)
{
    char buf[0x100];
    char buf2[0x100];
    VecFx32 mn;
    VecFx32 mx;
    VecFx32 pos;
    VecFx32 size;
    Hash_02038420 h1;
    Hash_02038420 h3;
    void *tex;
    Hash_02038420 h4;
    Hash_02038420 none;
    ModelData *o;
    ModelGeometry *m;
    BOOL extra;
    void *p;
    int i;

    h1.v = NameHash_FromString(&h1, name);
    if (d.v == -1) {
        d.v = a.v + h1.v;
    }
    p = ((void * (*)(void *, Hash_02038420))AssetCache_Find)((*(void * *)&gAssetCache), d);
    if (p != NULL) {
        return p;
    }
    o = _Znwm(0x68);
    if (o != NULL) {
        Init_02038420(o, d);
    }
    (*(Hash_02038420 *)&o->package) = a;
    (*(Hash_02038420 *)&o->name) = h1;
    o->isDirty = 0;
    o->lastAnimKey.hash = -1;
    o->lastTexAnimKey.hash = -1;
    o->lastAnimFrame = -1;
    o->lastTexAnimFrame = -1;
    o->billboardIgnoresParent = 0;
    o->geometry = ((ModelGeometry * (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_GetCompressedResource)((*(void * *)&gResourceManager), a, h1);
    o->ambient = 0xffff;
    extra = FALSE;
    tex = NULL;
    none.v = -1;
    h3 = none;
    if (!hasC && !f) {
        ((void (*)(char *, const char *))STD_CopyString)(buf, name);
        STD_ConcatenateString((s32)buf, (s32)data_02107bac);
        h3.v = NameHash_FromString(&h3, buf);
        if (((BOOL (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_HasResource)((*(void * *)&gResourceManager), a, h3)) {
            tex = ((ModelGeometry * (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_GetCompressedResource)((*(void * *)&gResourceManager), a, h3);
            DC_FlushRange(tex, ((u32 (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_GetDataSize)((*(void * *)&gResourceManager), a, h3));
            ((void (*)(void *, s32, s32))TexturePack_Upload)(tex, 0, 0);
            extra = TRUE;
            hasC = TRUE;
            c = &tex;
        }
    }
    if (hasC) {
        void *q;
        OS_SPrintf(buf2, data_02107bb8, name);
        h4.v = NameHash_FromString(&h4, buf2);
        q = ((void * (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_GetResource)((*(void * *)&gResourceManager), a, h4);
        ModelData_BindTextures((Obj_02038944 *)o, q, ((u32 (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_GetFileSize)((*(void * *)&gResourceManager), a, h4), e, hasC, (u32 *)c);
        ((void (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_ReleaseResource)((*(void * *)&gResourceManager), a, h4);
        if (extra) {
            ((void (*)(void *, Hash_02038420, Hash_02038420))ResourceManager_ReleaseResource)((*(void * *)&gResourceManager), a, h3);
        }
    }
    m = o->geometry;
    Set_02038420((VecFx32 *)&pos, m->minX, m->minY, m->minZ);
    Shl_02038420((VecFx32 *)&mn, (VecFx32 *)&pos, m->boundsShift);
    Set_02038420((VecFx32 *)&size, m->width, m->height, m->depth);
    Shl_02038420((VecFx32 *)&mx, (VecFx32 *)&size, m->boundsShift);
    Add_02038420((VecFx32 *)&mx, (VecFx32 *)&mx, (VecFx32 *)&mn);
    {
        const VecFx32 *p = &m->centre;
        o->centre.x = p->x;
        o->centre.y = p->y;
        o->centre.z = p->z;
    }
    o->radius = o->geometry->radius;
    for (i = 0; i < 0x20; i++) {
        o->jointChannels[i] = i;
    }
    AssetCache_Add((*(void * *)&gAssetCache), o);
    return o;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

ModelData *ModelData_dtor(ModelData *self) {
    self->unk_0 = ModelData_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->package, self->name);
    return self;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void _ZdlPv(void *p);

ModelData *ModelData_deletingDtor(ModelData *self) {
    self->unk_0 = ModelData_vtable;
    ResourceManager_ReleaseResource(gResourceManager, self->package, self->name);
    _ZdlPv(self);
    return self;
}

void ModelData_SetAmbient(UnkStruct_02038684 *self, u16 v) {
    u32 i;
    if (self->unk3c != v) {
        for (i = 0; i < self->sub->count; i++) {
            s32 off = self->sub->ents[i].off;
            if (off != -1) {
                { u32 *p = (u32 *)(self->sub->data + off); *p = (*p & 0x7fff) | (v << 16) | 0x8000; }
            }
        }
        self->unk3c = v;
        self->unkC = 1;
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void ModelData_SetTextureMatrix(ModelData *self, s32 i, W9Blob40 *src) {
    ModelGeometry *sub = self->geometry;
    s32 off = sub->materials[i].texMtxOffset;
    if (off != -1) {
        *(W9Blob40 *)(((u8 *)&sub->displayList) + off) = *src;
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

s32 ModelData_FindMaterial(ModelData *self, NameHash key) {
    u32 i;
    for (i = 0; i < self->geometry->numMaterials; i++) {
        ModelMaterial *e = &self->geometry->materials[i];
        if (e->name.hash == key.hash) return i;
    }
    return -1;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

s32 ModelData_FindNextMaterial(ModelData *self, u32 start, NameHash key) {
    u32 i;
    for (i = start + 1; i < self->geometry->numMaterials; i++) {
        ModelMaterial *e = &self->geometry->materials[i];
        if (e->name.hash == key.hash) return i;
    }
    return -1;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

s32 ModelData_FindNode(ModelData *self, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < self->geometry->numNodes; i++) {
        u32 *e = &((u32 *)&self->geometry->nodeNames)[i];
        if (*e == key.v) return i;
    }
    return -1;
}

void ModelData_Draw(ModelData *p)
{
    Mtx33_020387c0 m1;
    Mtx33_020387c0 cam1;
    Mtx33_020387c0 m2;
    Mtx33_020387c0 cam2;
    s32 i;

    if (p->geometry->billboardMask != 0) {
        if (p->billboardIgnoresParent) {
            MTX_Transpose33_((const fx32 *)data_027e0124, (fx32 *)&cam1);
            Mtx33_Mul((const Mtx33_01ffeb98 *)&(*(Mtx33_020387c0 *)&gCameraBasis), (const Mtx33_01ffeb98 *)&cam1, (Mtx33_01ffeb98 *)&m1);
        } else {
            m1 = (*(Mtx33_020387c0 *)&gCameraBasis);
        }
        for (i = 0; i < p->geometry->numNodes; i++) {
            if ((1 << i) & p->geometry->billboardMask) {
                *(Mtx33_020387c0 *)&p->geometry->displayList[i * 18 + 1] = m1;
            }
        }
        p->isDirty = 1;
    }
    if (p->geometry->billboardUprightMask != 0) {
        if (p->billboardIgnoresParent) {
            MTX_Transpose33_((const fx32 *)data_027e0124, (fx32 *)&cam2);
            Mtx33_Mul((const Mtx33_01ffeb98 *)&(*(Mtx33_020387c0 *)&gCameraBasisUpright), (const Mtx33_01ffeb98 *)&cam2, (Mtx33_01ffeb98 *)&m2);
        } else {
            m2 = (*(Mtx33_020387c0 *)&gCameraBasisUpright);
        }
        for (i = 0; i < p->geometry->numNodes; i++) {
            if ((1 << i) & p->geometry->billboardUprightMask) {
                *(Mtx33_020387c0 *)&p->geometry->displayList[i * 18 + 1] = m2;
            }
        }
        p->isDirty = 1;
    }
    if (p->isDirty) {
        DC_FlushRange((SNDSharedWork *)p->geometry->displayList, p->geometry->displayListSize);
        p->isDirty = 0;
    }
    NNS_G3dGeSendDL((const u32 *)p->geometry->displayList, p->geometry->displayListSize);
}

void ModelData_GetPackedBounds(ModelData *self, u32 *a, s16 *b, s16 *c, s16 *d, s16 *e, s16 *f, s16 *g) {
    *a = self->geometry->boundsShift;
    *b = self->geometry->minX;
    *c = self->geometry->minY;
    *d = self->geometry->minZ;
    *e = self->geometry->width;
    *f = self->geometry->height;
    *g = self->geometry->depth;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void ModelData_BindTextures(Obj_02038944 *o, TextureRemapEntry *ents, u32 size, u8 alloc, s32 count, u32 *handles)
{
    GXDLInfo d;
    u32 h;
    u32 w;
    s32 n;
    s32 i;
    u32 fmt;
    u32 v;
    s32 j;

    n = size / 0x30;
    if (alloc) {
        o->f40 = __cxa_vec_new(n, 0xc, (u32)NULL, ((void (*)(void *))TextureSlot_ctor), 0);
    } else {
        o->f40 = NULL;
    }
    o->f44 = 0;
    for (i = 0; i < n; ents++, i++) {
        u32 val;
        h = 0;
        fmt = 4;
        if (ents->texName[0] != 0) {
            u8 *base;
            v = -1;
            for (j = 0; j < count && v == -1; j++) {
                v = TexturePack_FindTexture((TexturePack *)handles[j], ents->texName);
            }
            fmt = (v & 0x1c000000) >> 26;
            base = o->f20 + 0x4bc;
            d.curr_cmd = base + ents->texCommandOffset;
            d.curr_param = (u32 *)(base + ents->texParamOffset);
            d.bottom = 0;
            d.length = -1;
            d.param0_cmd_flg = 0;
            G3CS_Direct1(&d, 0x2a, (*(u32 *)(base + ents->texParamOffset) & 0xc0030000) | v);
            if (alloc) {
                TextureSlot *s = o->f40;
                u32 k = o->f44;
                s[k].name.hash = NameHash_FromString(&s[k].name, ents->texName);
                Texture_GetDataSizes(fmt, (v & 0x700000) >> 20, (v & 0x3800000) >> 23, &w, &h);
                o->f40[o->f44].texParam = ((w >> 4) << 16) | (u16)v;
            }
        }
        if (ents->plttName[0] != 0) {
            u32 sh;
            u8 *base;
            v = -1;
            for (j = 0; j < count && v == -1; j++) {
                v = TexturePack_FindPalette((TexturePack *)handles[j], ents->plttName);
            }
            base = o->f20 + 0x4bc;
            d.curr_cmd = base + ents->plttCommandOffset;
            d.curr_param = (u32 *)(base + ents->plttParamOffset);
            d.bottom = 0;
            d.length = -1;
            d.param0_cmd_flg = 0;
            sh = 3;
            if (fmt != 2) {
                sh = 4;
            }
            G3CS_Direct1(&d, 0x2b, v >> sh);
            if (!alloc) {
                continue;
            }
            val = ((h >> 3) << 16) | (u16)(v >> 3);
        } else {
            if (!alloc) {
                continue;
            }
            val = 0;
        }
        o->f40[o->f44].plttParam = val;
        o->f44++;
    }
}

void TextureSlot_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void ModelData_SetPolygonId(ModelData *self, u32 id) {
    ModelGeometry *sub = self->geometry;
    u32 *p = (u32 *)((u8 *)&sub->displayList);
    u32 *end = (u32 *)((u8 *)p + (sub->displayListSize & ~3));
    u32 v = id << 24;
    while (p < end) {
        u32 cmd = *p++;
        s32 i;
        for (i = 3; i >= 0; i--) {
            u32 op;
            if (p >= end) break;
            op = cmd & 0x7f;
            cmd >>= 8;
            if (op == 0x29) {
                *p = (*p & 0xc0ffffff) | v;
                self->isDirty = 1;
            }
            p += kGxCommandParamCount[op];
        }
    }
}

#pragma thumb reset

