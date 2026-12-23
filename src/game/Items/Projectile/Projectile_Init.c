#include <nitro/types.h>

typedef struct { u32 v; } Hash_0201c954;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0x2e - 0x1c];
    u8 f2e;
    u8 pad2f[0x44 - 0x2f];
    s32 f44;
} Mdl_0201c954;

typedef struct {
    u8 pad0[0x40];
    Mdl_0201c954 *f40;
    u8 pad44[0x50 - 0x44];
    s32 f50;
    u8 pad54[0x58 - 0x54];
    s32 f58;
    u8 pad5c[0x6c - 0x5c];
    void *f6c;
    u8 f70[0x84 - 0x70];
    s32 f84;
    u8 pad88[0xa0 - 0x88];
    s32 fa0;
} Obj_0201c954;

extern char data_02104e48[];
extern char data_02104e54[];
extern char data_02104e5c[];
extern char data_02104e64[];
extern char data_02104e6c[];
extern char data_02104e74[];
extern char data_02104e7c[];
extern char data_02104e84[];
extern char data_02104e8c[];
extern char data_02104e9c[];
extern char data_02104ea4[];
extern char data_02104eac[];
extern char data_02104ebc[];
extern char data_02104ec4[];
extern char data_02104ecc[];
extern char data_02104ed8[];
extern void *gRenderList;
extern void *gAssetCache;
extern char data_02104ee4[];
extern void *gMinimap;

void Entity_Init(Obj_0201c954 *o);
void Entity_BindModelTransform(Obj_0201c954 *o);
u32 NameHash_FromString(Hash_0201c954 *h, const char *s);
void *ModelData_Load(Hash_0201c954 a, const char *b, u32 c, Hash_0201c954 d, u8 e, u8 f);
Mdl_0201c954 *Model_CreateWithLods(void **res, s32 n);
void RenderList_Add(void *a, void *p, u32 b);
void AssetCache_Release(void *mgr, void *p);
void MinimapItem_Init(void *a, s32 n, Obj_0201c954 *o, const char *s);
void MinimapItem_SetCell(void *a, s32 n);
void Minimap_AddItem(void *mgr, void *a);
void *_Znwm(u32 size);
void *Trail_ctor(void *p, Obj_0201c954 *o, s32 a, s32 b, s32 c);

#pragma thumb on

static inline Hash_0201c954 MkHash_0201c954(const char *s)
{
    Hash_0201c954 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline Hash_0201c954 NoneH_0201c954(void)
{
    Hash_0201c954 h;
    h.v = -1;
    return h;
}

static inline Hash_0201c954 NoneH2_0201c954(void)
{
    return NoneH_0201c954();
}

static inline void *Load_0201c954(const char *h, const char *n)
{
    return ModelData_Load(MkHash_0201c954(h), n, 0, NoneH2_0201c954(), 0, 0);
}

BOOL Projectile_Init(Obj_0201c954 *o)
{
    void *res[14];
    s32 i;
    void *p;

    Entity_Init(o);
    res[0] = ModelData_Load(MkHash_0201c954(data_02104e48), data_02104e54, 0, NoneH_0201c954(), 0, 0);
    res[1] = Load_0201c954(data_02104e48, data_02104e5c);
    res[2] = Load_0201c954(data_02104e48, data_02104e64);
    res[3] = Load_0201c954(data_02104e48, data_02104e6c);
    res[4] = Load_0201c954(data_02104e48, data_02104e74);
    res[5] = Load_0201c954(data_02104e48, data_02104e7c);
    res[6] = Load_0201c954(data_02104e48, data_02104e84);
    res[7] = Load_0201c954(data_02104e8c, data_02104e9c);
    res[8] = Load_0201c954(data_02104e8c, data_02104ea4);
    res[9] = Load_0201c954(data_02104e48, data_02104eac);
    res[10] = Load_0201c954(data_02104e48, data_02104ebc);
    res[11] = Load_0201c954(data_02104e48, data_02104ec4);
    res[12] = Load_0201c954(data_02104e48, data_02104ecc);
    res[13] = Load_0201c954(data_02104e48, data_02104ed8);
    o->f40 = Model_CreateWithLods(res, 14);
    o->f40->f18 = 0;
    RenderList_Add(gRenderList, o->f40, 1);
    o->f40->f44 = 0xcd;
    o->f40->f2e = 0;
    Entity_BindModelTransform(o);
    for (i = 0; i < 14; i++) {
        if (res[i] != 0) {
            AssetCache_Release(gAssetCache, res[i]);
        }
    }
    o->f58 = 0;
    MinimapItem_Init(o->f70, 4, o, data_02104ee4);
    MinimapItem_SetCell(o->f70, 0);
    o->f70[0] = 0;
    if (gMinimap != 0) {
        Minimap_AddItem(gMinimap, o->f70);
    }
    p = _Znwm(0x1b4);
    if (p != 0) {
        p = Trail_ctor(p, o, 0x1f, 0x309f, 0);
    }
    o->f6c = p;
    RenderList_Add(gRenderList, p, 1);
    o->f84 = 0x14000;
    o->f50 = 0;
    o->fa0 = 5;
    return TRUE;
}

#pragma thumb reset
