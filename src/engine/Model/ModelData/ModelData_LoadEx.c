#include <nitro/types.h>
#include <w1/handle.h>

typedef UnkStruct_Handle4 Hash_02038420;
typedef struct { s32 x, y, z; } Vec_02038420;

typedef struct {
    u8 pad0[0xc];
    u32 shift;
    s16 x, y, z;
    s16 w, h, d;
    Vec_02038420 f1c;
    u32 f28;
} Model_02038420;

typedef struct {
    void *vtbl;
    Hash_02038420 f4;
    u32 f8;
    u8 fc;
    u8 fd;
    u8 pade[2];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    Model_02038420 *f20;
    Hash_02038420 f24;
    Hash_02038420 f28;
    u32 f2c;
    Vec_02038420 f30;
    u16 f3c;
    u8 pad3e[0x48 - 0x3e];
    u8 f48[0x20];
} Obj_02038420;

/* Same layout as Vec; the cast to a second type keeps the locals in memory. */
typedef struct { s32 x, y, z; } V2_02038420;

static inline void Set_02038420(V2_02038420 *d, s32 x, s32 y, s32 z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Shl_02038420(V2_02038420 *d, const V2_02038420 *a, s32 k)
{
    Set_02038420(d, a->x << k, a->y << k, a->z << k);
}

static inline void Add_02038420(V2_02038420 *d, const V2_02038420 *a, const V2_02038420 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

extern void *gAssetCache;
extern void *gResourceManager;
extern u8 ModelData_vtable[];
extern char data_02107bac[];
extern char data_02107bb8[];

u32 NameHash_FromString(Hash_02038420 *h, const char *s);
void *AssetCache_Find(void *mgr, Hash_02038420 h);
void *_Znwm(u32 size);
Model_02038420 *ResourceManager_GetCompressedResource(void *mgr, Hash_02038420 a, Hash_02038420 b);
void STD_CopyString(char *dst, const char *src);
void STD_ConcatenateString(char *dst, const char *src);
BOOL ResourceManager_HasResource(void *mgr, Hash_02038420 a, Hash_02038420 b);
u32 ResourceManager_GetDataSize(void *mgr, Hash_02038420 a, Hash_02038420 b);
void DC_FlushRange(void *p, u32 v);
void TexturePack_Upload(void *p, s32 a, s32 b);
void OS_SPrintf(char *dst, const char *fmt, ...);
void *ResourceManager_GetResource(void *mgr, Hash_02038420 a, Hash_02038420 b);
u32 ResourceManager_GetFileSize(void *mgr, Hash_02038420 a, Hash_02038420 b);
void ModelData_BindTextures(Obj_02038420 *o, void *a, u32 b, u8 e, BOOL hasC, void **c);
void ResourceManager_ReleaseResource(void *mgr, Hash_02038420 a, Hash_02038420 b);
void AssetCache_Add(void *mgr, Obj_02038420 *o);

static inline void Init_02038420(Obj_02038420 *o, Hash_02038420 d)
{
    o->f4 = d;
    o->f8 = 0;
    o->vtbl = ModelData_vtable;
    o->f10 = -1;
    o->f18 = -1;
    o->f24.v = -1;
    o->f28.v = -1;
}

#pragma thumb on

Obj_02038420 *ModelData_LoadEx(Hash_02038420 a, const char *name, void **c, BOOL hasC, Hash_02038420 d, u8 e, u8 f)
{
    char buf[0x100];
    char buf2[0x100];
    Vec_02038420 mn;
    Vec_02038420 mx;
    Vec_02038420 pos;
    Vec_02038420 size;
    Hash_02038420 h1;
    Hash_02038420 h3;
    void *tex;
    Hash_02038420 h4;
    Hash_02038420 none;
    Obj_02038420 *o;
    Model_02038420 *m;
    BOOL extra;
    void *p;
    int i;

    h1.v = NameHash_FromString(&h1, name);
    if (d.v == -1) {
        d.v = a.v + h1.v;
    }
    p = AssetCache_Find(gAssetCache, d);
    if (p != NULL) {
        return p;
    }
    o = _Znwm(0x68);
    if (o != NULL) {
        Init_02038420(o, d);
    }
    o->f24 = a;
    o->f28 = h1;
    o->fc = 0;
    o->f10 = -1;
    o->f18 = -1;
    o->f14 = -1;
    o->f1c = -1;
    o->fd = 0;
    o->f20 = ResourceManager_GetCompressedResource(gResourceManager, a, h1);
    o->f3c = 0xffff;
    extra = FALSE;
    tex = NULL;
    none.v = -1;
    h3 = none;
    if (!hasC && !f) {
        STD_CopyString(buf, name);
        STD_ConcatenateString(buf, data_02107bac);
        h3.v = NameHash_FromString(&h3, buf);
        if (ResourceManager_HasResource(gResourceManager, a, h3)) {
            tex = ResourceManager_GetCompressedResource(gResourceManager, a, h3);
            DC_FlushRange(tex, ResourceManager_GetDataSize(gResourceManager, a, h3));
            TexturePack_Upload(tex, 0, 0);
            extra = TRUE;
            hasC = TRUE;
            c = &tex;
        }
    }
    if (hasC) {
        void *q;
        OS_SPrintf(buf2, data_02107bb8, name);
        h4.v = NameHash_FromString(&h4, buf2);
        q = ResourceManager_GetResource(gResourceManager, a, h4);
        ModelData_BindTextures(o, q, ResourceManager_GetFileSize(gResourceManager, a, h4), e, hasC, c);
        ResourceManager_ReleaseResource(gResourceManager, a, h4);
        if (extra) {
            ResourceManager_ReleaseResource(gResourceManager, a, h3);
        }
    }
    m = o->f20;
    Set_02038420((V2_02038420 *)&pos, m->x, m->y, m->z);
    Shl_02038420((V2_02038420 *)&mn, (V2_02038420 *)&pos, m->shift);
    Set_02038420((V2_02038420 *)&size, m->w, m->h, m->d);
    Shl_02038420((V2_02038420 *)&mx, (V2_02038420 *)&size, m->shift);
    Add_02038420((V2_02038420 *)&mx, (V2_02038420 *)&mx, (V2_02038420 *)&mn);
    {
        const Vec_02038420 *p = &m->f1c;
        o->f30.x = p->x;
        o->f30.y = p->y;
        o->f30.z = p->z;
    }
    o->f2c = o->f20->f28;
    for (i = 0; i < 0x20; i++) {
        o->f48[i] = i;
    }
    AssetCache_Add(gAssetCache, o);
    return o;
}

#pragma thumb reset
