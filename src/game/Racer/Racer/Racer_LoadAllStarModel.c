#include <nitro/types.h>

typedef struct { u32 v; } Hash_0202912c;

typedef struct {
    const char *name;
    u8 pad4[0x14];
} Ent_0202912c;

typedef struct {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x14 - 0xf];
    void **f14;
    u8 pad18[0x20 - 0x18];
    void *f20;
    void *f24;
    void *f28;
    u8 pad2c;
    u8 f2d;
    u8 pad2e[0x7c - 0x2e];
    void *f7c;
    void *f80;
} Mdl_0202912c;

typedef struct {
    u8 pad0[4];
    u8 f4[0xc];
    u8 f10[0x24];
    u8 f34[0x83c - 0x34];
    s32 f83c;
    u8 pad840[0xc4c - 0x840];
    Mdl_0202912c *fc4c;
    u8 padc50[2];
    u8 fc52;
} Obj_0202912c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
} Tex_0202912c;

extern Ent_0202912c kCharacters[];
extern char data_0210638c[];
extern char data_02106748[];
extern char data_0210675c[];
extern void *gAssetCache;
extern void *gResourceManager;
extern void *gRenderList;
extern u8 gHeapUseTemp;
extern Tex_0202912c sRacerShared;

void Heap_Push(s32 a);
void Heap_Pop(void);
u32 NameHash_FromString(Hash_0202912c *h, const char *s);
void *ModelData_Load(Hash_0202912c a, const char *b, u32 c, Hash_0202912c d, u8 e, u8 f);
Mdl_0202912c *Model_Create(void *p);
void AssetCache_Release(void *mgr, void *p);
void Model_CreateAnimPlayer(Mdl_0202912c *p);
void RenderList_Add(void *a, Mdl_0202912c *p, u32 b);
void *ResourceManager_GetCompressedResource(void *mgr, Hash_0202912c a, Hash_0202912c b);
void *ResourceManager_GetResource(void *mgr, Hash_0202912c a, Hash_0202912c b);
u32 ResourceManager_GetFileSize(void *mgr, Hash_0202912c a, Hash_0202912c b);
u32 ResourceManager_GetDataSize(void *mgr, Hash_0202912c a, Hash_0202912c b);
void ResourceManager_ReleaseResource(void *mgr, Hash_0202912c a, Hash_0202912c b);
void DC_FlushRange(void *p, u32 size);
void TexturePack_Upload(void *p, u32 a, u32 b);
void ModelData_BindTextures(void *o, void *ents, u32 size, u8 alloc, s32 count, void **handles);
void Heap_ResetTemp(void);
void Racer_AnimateEggPart(void);
void Racer_AnimateModelPart(void);

#pragma thumb on

static inline Hash_0202912c MkHash_0202912c(const char *s)
{
    Hash_0202912c h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline void SetBufs_0202912c(Mdl_0202912c *m, void *a, void *b, void *c)
{
    m->f20 = a;
    m->f24 = b;
    m->f28 = c;
}

static inline void SetCb_0202912c(Mdl_0202912c *m, void *f, void *arg)
{
    m->f7c = f;
    m->f80 = arg;
}

static inline Hash_0202912c NoneH_0202912c(void)
{
    Hash_0202912c h;
    h.v = -1;
    return h;
}

void Racer_LoadAllStarModel(Obj_0202912c *o)
{
    void *tex;
    void *res;
    void *ents;
    u32 size;

    Heap_Push(1);
    res = ModelData_Load(MkHash_0202912c(kCharacters[o->f83c].name), data_0210638c, 0, NoneH_0202912c(), 0, 1);
    o->fc4c = Model_Create(res);
    if (res != 0) {
        AssetCache_Release(gAssetCache, res);
    }
    Model_CreateAnimPlayer(o->fc4c);
    o->fc4c->fe = 2;
    o->fc4c->f2d = 0;
    SetBufs_0202912c(o->fc4c, o->f4, o->f10, o->f34);
    if (o->f83c == 0xd) {
        SetCb_0202912c(o->fc4c, (void *)Racer_AnimateEggPart, o);
    } else if (o->f83c == 2 || o->f83c == 10 || o->f83c == 5 || o->f83c == 12) {
        SetCb_0202912c(o->fc4c, (void *)Racer_AnimateModelPart, o);
    }
    Heap_Pop();
    RenderList_Add(gRenderList, o->fc4c, 1);
    gHeapUseTemp = 1;
    tex = ResourceManager_GetCompressedResource(gResourceManager, MkHash_0202912c(kCharacters[o->f83c].name), MkHash_0202912c(data_02106748));
    ents = ResourceManager_GetResource(gResourceManager, MkHash_0202912c(kCharacters[o->f83c].name), MkHash_0202912c(data_0210675c));
    size = ResourceManager_GetFileSize(gResourceManager, MkHash_0202912c(kCharacters[o->f83c].name), MkHash_0202912c(data_0210675c));
    DC_FlushRange(tex, ResourceManager_GetDataSize(gResourceManager, MkHash_0202912c(kCharacters[o->f83c].name), MkHash_0202912c(data_02106748)));
    TexturePack_Upload(tex, sRacerShared.f8, sRacerShared.f4);
    ModelData_BindTextures(*o->fc4c->f14, ents, size, 0, 1, &tex);
    ResourceManager_ReleaseResource(gResourceManager, MkHash_0202912c(kCharacters[o->f83c].name), MkHash_0202912c(data_0210675c));
    ResourceManager_ReleaseResource(gResourceManager, MkHash_0202912c(kCharacters[o->f83c].name), MkHash_0202912c(data_02106748));
    gHeapUseTemp = 0;
    Heap_ResetTemp();
    sRacerShared.f0 = 1;
    o->fc52 = 1;
}

#pragma thumb reset
