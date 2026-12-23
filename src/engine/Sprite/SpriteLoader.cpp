// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Sprite/SpriteLoader.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/ResourceManager.h"
#include "engine/Sprite/AnimatedSprite.h"
#include "engine/Sprite/BgScreen.h"
#include "engine/Sprite/CellAnim.h"
#include "engine/Sprite/CellInfo.h"
#include "engine/Sprite/CharInfo.h"
#include "engine/Sprite/PaletteInfo.h"
#include "engine/Sprite/ScreenInfo.h"
#include "engine/Sprite/Sprite.h"
#include "game/Racer/Racer.h"

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znam(u32 size);
extern "C" void *_Znwm(u32 size);

extern "C" {

}

#pragma thumb on

static inline NameHash MakeHash_0203ec04(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline NameHash GetKey_0203ec04(const NameHash &h, NameHash n)
{
    FSFileID p = ResourceManager_GetFileId(gResourceManager, h, n);
    NameHash k;
    k.hash = p.file_id;
    return k;
}

static inline void *GetRes_0203ec04(const NameHash &h, NameHash n)
{
    return ResourceManager_GetResource(gResourceManager, h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ec04(NameHash q)
{
    NameHash k;
    k = q;
    return (u8 *)CharInfoCache_Find(k);
}

static inline u8 *Load1_0203ec04(void *res, NameHash k, s32 a)
{
    u8 *o = (u8 *)PaletteInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x6c);
        if (o != NULL) {
            o = ((u8 * (*)(void *, void *, s32, s32, NameHash))PaletteInfo_ctor)(o, res, a, 1, k);
        }
        PaletteInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load2_0203ec04(void *res, NameHash k, s32 a)
{
    u8 *o = Find2_0203ec04(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x50);
        if (o != NULL) {
            o = (u8 *)CharInfo_ctor((UnkStruct_0203e820 *)o, res, a, k);
        }
        CharInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load3_0203ec04(void *res, NameHash k)
{
    u8 *o = (u8 *)CellInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x18);
        if (o != NULL) {
            o = (u8 *)CellInfo_ctor((UnkStruct_0203e338 *)o, res, k);
        }
        CellInfoCache_Add(o);
    }
    return o;
}

u8 *Sprite_Load(const char *name, NameHash h, s32 a2)
{
    char buf[0x100];
    char *d;
    const char *s;
    NameHash k1;
    u8 *o1;
    u8 *o2;
    u8 *o3;
    u8 *o;

    s = data_02108004;
    d = buf;
    while (*name) {
        *d++ = *name++;
    }
    while (*s) {
        *d++ = *s++;
    }
    *d = 0;
    ResourceManager_LoadPackage(gResourceManager, h, buf);

    o1 = Load1_0203ec04(GetRes_0203ec04(h, MakeHash_0203ec04(data_0210800c)),
                        (k1 = GetKey_0203ec04(h, MakeHash_0203ec04(data_0210800c))), a2);
    o2 = Load2_0203ec04(GetRes_0203ec04(h, MakeHash_0203ec04(data_02108014)),
                        GetKey_0203ec04(h, MakeHash_0203ec04(data_02108014)), a2);
    o3 = Load3_0203ec04(GetRes_0203ec04(h, MakeHash_0203ec04(data_02108020)), h);

    o = (u8 *)_Znwm(0x44);
    if (o != NULL) {
        o = (u8 *)Sprite_ctor((Sprite *)o, (s32)o3, (s32)o1, (s32)o2);
    }
    *(u32 *)(o + 0x34) = h.hash;
    *(u32 *)(o + 0x38) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x3c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x40) = *(u32 *)(o1 + 0x64);
    return o;
}

#pragma thumb reset

extern "C" {

}

#pragma thumb on

static inline NameHash MakeHash_0203ed9c(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline NameHash GetKey_0203ed9c(const NameHash &h, NameHash n)
{
    FSFileID p = ResourceManager_GetFileId((ResourceManager *)(*(void * *)&gResourceManager), h, n);
    NameHash k;
    k.hash = p.file_id;
    return k;
}

static inline void *GetRes_0203ed9c(const NameHash &h, NameHash n)
{
    return ResourceManager_GetResource((ResourceManager *)(*(void * *)&gResourceManager), h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ed9c(NameHash q)
{
    NameHash k;
    k = q;
    return (u8 *)CharInfoCache_Find(k);
}

static inline u8 *Load1_0203ed9c(void *res, NameHash k, s32 a)
{
    u8 *o = (u8 *)PaletteInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x6c);
        if (o != NULL) {
            o = ((u8 * (*)(void *, void *, s32, s32, NameHash))PaletteInfo_ctor)(o, res, a, 1, k);
        }
        PaletteInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load2_0203ed9c(void *res, NameHash k, s32 a)
{
    u8 *o = Find2_0203ed9c(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x50);
        if (o != NULL) {
            o = (u8 *)CharInfo_ctor((UnkStruct_0203e820 *)o, res, a, k);
        }
        CharInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load3_0203ed9c(void *res, NameHash k)
{
    u8 *o = (u8 *)CellInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x18);
        if (o != NULL) {
            o = (u8 *)CellInfo_ctor((UnkStruct_0203e338 *)o, res, k);
        }
        CellInfoCache_Add(o);
    }
    return o;
}

static inline u32 GetSize_0203ed9c(const NameHash &h, NameHash n)
{
    return ResourceManager_GetFileSize((ResourceManager *)(*(void * *)&gResourceManager), h, n);
}

static inline void Read_0203ed9c(const NameHash &h, NameHash n, void *dst, u32 size)
{
    ((s32 (*)(void *, NameHash, NameHash, void *, u32, u32))ResourceManager_ReadResource)((*(void * *)&gResourceManager), h, n, dst, size, 0);
}

/* Optional animation: the two keys are named locals (sizeKey takes the lower slot). */
static inline u8 *Load4_0203ed9c(const NameHash &h, u8 *nod)
{
    void *data;
    u32 size;
    NameHash sizeKey;
    NameHash dataKey;
    u8 *o;

    sizeKey.hash = NameHash_FromString(&sizeKey, (const s8 *)data_0210802c);
    size = GetSize_0203ed9c(h, sizeKey);
    if (size == 0) {
        return 0;
    }
    data = _Znam(size);
    dataKey.hash = NameHash_FromString(&dataKey, (const s8 *)data_0210802c);
    Read_0203ed9c(h, dataKey, data, size);
    o = (u8 *)_Znwm(0x64);
    if (o != NULL) {
        o = (u8 *)CellAnim_ctor((CellAnim *)o, data, (CellInfo *)nod);
    }
    return o;
}

u8 *AnimatedSprite_Load(const char *name, NameHash h, s32 a2)
{
    char buf[0x100];
    char *d;
    const char *s;
    NameHash k1;
    u8 *o1;
    u8 *o2;
    u8 *o3;
    u8 *o4;
    u8 *o;

    s = data_02108004;
    d = buf;
    while (*name) {
        *d++ = *name++;
    }
    while (*s) {
        *d++ = *s++;
    }
    *d = 0;
    ((void (*)(void *, NameHash, char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), h, buf);

    o1 = Load1_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_0210800c)),
                        (k1 = GetKey_0203ed9c(h, MakeHash_0203ed9c(data_0210800c))), a2);
    o2 = Load2_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_02108014)),
                        GetKey_0203ed9c(h, MakeHash_0203ed9c(data_02108014)), a2);
    o3 = Load3_0203ed9c(GetRes_0203ed9c(h, MakeHash_0203ed9c(data_02108020)), h);
    o4 = Load4_0203ed9c(h, o3);

    o = (u8 *)_Znwm(0x4c);
    if (o != NULL) {
        o = (u8 *)AnimatedSprite_ctor((AnimatedSprite *)o, (s32)o3, (s32)o1, (s32)o2, (s32)o4);
    }
    *(u32 *)(o + 0x38) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x3c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x34) = h.hash;
    return o;
}

#pragma thumb reset

extern "C" {

}

#pragma thumb on

static inline NameHash MakeHash_0203ef94(const char *s)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline NameHash GetKey_0203ef94(const NameHash &h, NameHash n)
{
    FSFileID p = ResourceManager_GetFileId(gResourceManager, h, n);
    NameHash k;
    k.hash = p.file_id;
    return k;
}

static inline void *GetRes_0203ef94(const NameHash &h, NameHash n)
{
    return ResourceManager_GetResource(gResourceManager, h, n);
}

/* The extra key copy only exists for this cache; it owns two dead stack words. */
static inline u8 *Find2_0203ef94(NameHash q)
{
    NameHash k;
    k = q;
    return (u8 *)CharInfoCache_Find(k);
}

static inline u8 *Load1_0203ef94(void *res, NameHash k, s32 a)
{
    u8 *o = (u8 *)PaletteInfoCache_Find(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x6c);
        if (o != NULL) {
            o = ((u8 * (*)(void *, void *, s32, s32, NameHash))PaletteInfo_ctor)(o, res, a, 2, k);
        }
        PaletteInfoCache_Add(o);
    }
    return o;
}

static inline u8 *Load2_0203ef94(void *res, NameHash k, s32 a)
{
    u8 *o = Find2_0203ef94(k);
    if (o == NULL) {
        o = (u8 *)_Znwm(0x50);
        if (o != NULL) {
            o = (u8 *)CharInfo_ctor((UnkStruct_0203e820 *)o, res, a, k);
        }
        CharInfoCache_Add(o);
    }
    return o;
}

static inline void *Load3_0203ef94(void *res)
{
    void *o = _Znwm(4);
    if (o != NULL) {
        o = (void *)ScreenInfo_ctor((u8 *)o, (s32)res);
    }
    return o;
}

u8 *BgScreen_Load(const char *name, NameHash h, s32 a2)
{
    char buf[0x100];
    char *d;
    const char *s;
    NameHash k1;
    u8 *o1;
    u8 *o2;
    void *o3;
    u8 *o;

    s = data_02108004;
    d = buf;
    while (*name) {
        *d++ = *name++;
    }
    while (*s) {
        *d++ = *s++;
    }
    *d = 0;
    ResourceManager_LoadPackage(gResourceManager, h, buf);

    o1 = Load1_0203ef94(GetRes_0203ef94(h, MakeHash_0203ef94(data_0210800c)),
                        (k1 = GetKey_0203ef94(h, MakeHash_0203ef94(data_0210800c))), a2);
    o2 = Load2_0203ef94(GetRes_0203ef94(h, MakeHash_0203ef94(data_02108014)),
                        GetKey_0203ef94(h, MakeHash_0203ef94(data_02108014)), a2);
    o3 = Load3_0203ef94(GetRes_0203ef94(h, MakeHash_0203ef94(data_02108038)));

    o = (u8 *)_Znwm(0x34);
    if (o != NULL) {
        o = (u8 *)BgScreen_ctor((BgScreen *)o, (s32)o1, (s32)o2, (s32)o3, a2);
    }
    *(u32 *)(o + 0x30) = *(u32 *)(o1 + 0x64);
    *(u32 *)(o + 0x2c) = *(u32 *)(o2 + 0x48);
    *(u32 *)(o + 0x28) = h.hash;
    return o;
}

struct UnkObj_0203f118 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u8 pad4[0x30];
    NameHash f34;
    u32 f38;
    u32 f3c;
};

extern "C" {

static inline BOOL Has(u32 idv, const char *name) {
    NameHash h;
    NameHash id;
    id.hash = idv;
    h.hash = NameHash_FromString(&h, (const s8 *)name);
    return ResourceManager_ReleaseResource(gResourceManager, id, h);
}

void Sprite_Unload(UnkObj_0203f118 *o) {
    if (o != NULL) {
        u32 id;
        o->v3();
        id = o->f34.hash;
        if (!Has(id, data_0210800c)) {
            ((void (*)(u32))PaletteInfoCache_Delete)(o->f38);
        }
        if (!Has(id, data_02108014)) {
            ((void (*)(u32))CharInfoCache_Delete)(o->f3c);
        }
        if (!Has(id, data_02108020)) {
            ((void (*)(u32))CellInfoCache_Delete)(id);
        }
        ((void (*)(void *, u32))ResourceManager_UnloadPackage)(gResourceManager, id);
        if (o != NULL) {
            o->v1();
        }
    }
}

}

struct UnkObj_0203f1b8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u8 pad4[0x30];
    NameHash f34;
    u32 f38;
    u32 f3c;
};

extern "C" {

void AnimatedSprite_Unload(UnkObj_0203f1b8 *o) {
    if (o != NULL) {
        u32 id;
        o->v3();
        id = o->f34.hash;
        if (!Has(id, data_0210800c)) {
            ((void (*)(u32))PaletteInfoCache_Delete)(o->f38);
        }
        if (!Has(id, data_02108014)) {
            ((void (*)(u32))CharInfoCache_Delete)(o->f3c);
        }
        if (!Has(id, data_02108020)) {
            ((void (*)(u32))CellInfoCache_Delete)(id);
        }
        ((void (*)(void *, u32))ResourceManager_UnloadPackage)(gResourceManager, id);
        if (o != NULL) {
            o->v1();
        }
    }
}

}

extern "C" {

void BgScreen_Unload(BgScreen *o) {
    if (o != NULL) {
        u32 id = o->package.hash;
        BgScreen_UnloadVram(o);
        if (!Has(id, data_0210800c)) {
            ((void (*)(u32))PaletteInfoCache_Delete)(o->paletteKey.hash);
        }
        if (!Has(id, data_02108014)) {
            ((void (*)(u32))CharInfoCache_Delete)(o->charKey.hash);
        }
        Has(id, data_02108038);
        ((void (*)(void *, u32))ResourceManager_UnloadPackage)(gResourceManager, id);
        if (o != NULL) {
            BgScreen_dtor((u8 *)o);
            _ZdlPv(o);
        }
    }
}

}

#pragma thumb reset

