#include <nitro/types.h>
#include <w1/handle.h>

typedef UnkStruct_Handle4 Hash_0203b414;
typedef struct { s32 x, y, z; } Vec_0203b414;
typedef struct { const char *n[7]; } Names_0203b414;

typedef struct {
    u8 pad0[0xd];
    u8 fd;
} Sub_0203b414;

typedef struct {
    u8 pad0[0x10];
    void *f10;
    Sub_0203b414 **f14;
    u8 pad18[0x2d - 0x18];
    u8 f2d;
} Model_0203b414;

typedef struct {
    u32 f0;
    Hash_0203b414 f4;
    const char *f8;
    void *fc;
    u32 f10;
    u32 f14;
} Desc_0203b414;

typedef struct {
    u8 pad0[0x34];
    Vec_0203b414 scale;
    Model_0203b414 *f40;
    u8 pad44[0x50 - 0x44];
    Hash_0203b414 f50;
    void *f54[1];
    void *f58;
    void *f5c;
    u8 pad60[0x70 - 0x60];
    void *f70[7];
    u8 pad8c[0x98 - 0x8c];
    u32 f98;
} Obj_0203b414;

extern s32 sAsfxScales[];
extern void *gAssetCache;
extern void *gResourceManager;
extern Names_0203b414 kAsfxAnimNames;
extern char data_02107e3c[];
extern char data_02107e4c[];
extern char data_02107e5c[];
extern void *gRenderList;

void Entity_Init(Obj_0203b414 *o, const Desc_0203b414 *d);
void STD_CopyString(char *dst, const char *src);
void *ModelData_Load(Hash_0203b414 a, const char *name, u32 c, Hash_0203b414 d, u8 e, u8 f);
Model_0203b414 *Model_Create(void *p);
void AssetCache_Release(void *mgr, void *p);
void Entity_BindModelTransform(Obj_0203b414 *o);
void sprintf(char *dst, const char *fmt, ...);
u32 NameHash_FromString(Hash_0203b414 *h, const char *s);
BOOL ResourceManager_HasResource(void *mgr, Hash_0203b414 a, Hash_0203b414 b);
void *ModelAnim_Load(Hash_0203b414 a, Hash_0203b414 b, Hash_0203b414 c, s32 d);
void *TexAnim_Load(Hash_0203b414 a, Hash_0203b414 b, Hash_0203b414 c);
void Model_CreateAnimPlayer(Model_0203b414 *m);
void AnimPlayer_SetDefault(void *a, void *b, s32 c, s32 d);
void RenderList_Add(void *a, Model_0203b414 *m, u32 c);

static inline void SetV_0203b414(s32 *v, s32 x, s32 y, s32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline Hash_0203b414 NoneH(void) { Hash_0203b414 n; n.v = -1; return n; }
#pragma thumb on

BOOL ASFXProp_Init(Obj_0203b414 *o, const Desc_0203b414 *d)
{
    char buf[0x100];
    Names_0203b414 names;
    Vec_0203b414 sv;
    s32 i;

    Entity_Init(o, d);
    {
        u32 k = d->f0;
        s32 s;
        o->f98 = k;
        s = sAsfxScales[k];
        SetV_0203b414((s32 *)&sv, s, s, s);
    }
    o->scale.x = sv.x;
    o->scale.y = sv.y;
    o->scale.z = sv.z;
    o->f50 = d->f4;
    STD_CopyString(buf, d->f8);
    if (d->fc == NULL) {
        Hash_0203b414 none;
        void *p;
        none.v = -1;
        p = ModelData_Load(o->f50, buf, d->f10, none, 0, 0);
        o->f40 = Model_Create(p);
        if (p != NULL) {
            AssetCache_Release(gAssetCache, p);
        }
    } else {
        o->f40 = Model_Create(d->fc);
    }
    Entity_BindModelTransform(o);
    (*o->f40->f14)->fd = 1;
    o->f40->f2d = 0;
    names = kAsfxAnimNames;
    for (i = 0; i < 7; i++) {
        Hash_0203b414 h;
        o->f54[i] = NULL;
        sprintf(buf, data_02107e3c, names.n[i]);
        h.v = NameHash_FromString(&h, buf);
        if (ResourceManager_HasResource(gResourceManager, o->f50, h)) {
            Hash_0203b414 h2;
            Hash_0203b414 none;
            h2.v = NameHash_FromString(&h2, buf);
            none.v = -1;
            o->f54[i] = ModelAnim_Load(o->f50, h2, none, 1);
        }
    }
    if (o->f5c == NULL) {
        Hash_0203b414 h;
        h.v = NameHash_FromString(&h, data_02107e4c);
        if (ResourceManager_HasResource(gResourceManager, o->f50, h)) {
            Hash_0203b414 h2;
            Hash_0203b414 none = NoneH();
            h2.v = NameHash_FromString(&h2, data_02107e4c);
            o->f5c = ModelAnim_Load(o->f50, h2, none, 1);
        }
    }
    Model_CreateAnimPlayer(o->f40);
    if (o->f5c != NULL) {
        AnimPlayer_SetDefault(o->f40->f10, o->f5c, 0x1000, 0);
    } else if (o->f58 != NULL) {
        AnimPlayer_SetDefault(o->f40->f10, o->f58, 0x1000, 0);
    } else {
        AnimPlayer_SetDefault(o->f40->f10, o->f54[0], 0x1000, 0);
    }
    for (i = 0; i < 7; i++) {
        Hash_0203b414 h;
        o->f70[i] = NULL;
        sprintf(buf, data_02107e5c, names.n[i]);
        h.v = NameHash_FromString(&h, buf);
        if (ResourceManager_HasResource(gResourceManager, o->f50, h)) {
            Hash_0203b414 h2;
            Hash_0203b414 none;
            h2.v = NameHash_FromString(&h2, buf);
            none.v = -1;
            o->f70[i] = TexAnim_Load(o->f50, h2, none);
        }
    }
    RenderList_Add(gRenderList, o->f40, d->f14);
    return TRUE;
}

#pragma thumb reset
