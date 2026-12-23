#include <nitro/types.h>
#include <w13/rand.h>

typedef struct { u32 v; } UnkHash_0200e804;

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkVec_0200e804;

typedef struct {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x40 - 0xf];
    u8 f40;
    u8 f41;
    u8 pad42[2];
    u32 f44;
} UnkModel_0200e804;

typedef struct {
    u8 pad0[0x34];
    UnkVec_0200e804 scale;
    UnkModel_0200e804 *f40;
    u8 pad44[0xc];
    u32 f50;
    u16 f54;
} UnkObj_0200e804;

typedef struct {
    u8 pad0[0x18];
    s32 type;
    u8 pad1c[0x28 - 0x1c];
} UnkEnt_0200e804;

typedef struct {
    s32 cur;
    u8 pad4[8];
    UnkEnt_0200e804 *tab;
} UnkG_0200e804;

extern UnkG_0200e804 *gTrackTable;
extern UnkRand_w13 gRandom;
extern char data_02103e24[];
extern char data_02103e2c[];
extern char data_02103e34[];
extern char data_02103e3c[];
extern char data_02103e40[];
extern char data_02103e48[];
extern char data_02103e50[];
extern void *gResourceManager;
extern void *gRenderList;
extern s32 sCollectibleCount;

void Entity_Init(UnkObj_0200e804 *o);
void sprintf(char *buf, const char *fmt, ...);
char *STD_CopyString(char *d, const char *s);
u32 NameHash_FromString(UnkHash_0200e804 *h, const char *s);
void ResourceManager_LoadPackage(void *a, UnkHash_0200e804 h, const char *s);
void Entity_LoadModel(UnkObj_0200e804 *o, UnkHash_0200e804 h, const char *s, int n);
void RenderList_Add(void *a, UnkModel_0200e804 *m, int n);

static inline void SetFlags_0200e804(UnkModel_0200e804 *m, u8 a, u8 b)
{
    m->f40 = a;
    m->f41 = b;
}

static inline void VecCopy_0200e804(const UnkVec_0200e804 *a, UnkVec_0200e804 *b)
{
    b->x = a->x;
    b->y = a->y;
    b->z = a->z;
}

#pragma thumb on

BOOL Collectible_Init(UnkObj_0200e804 *o)
{
    char buf[0x18];
    UnkVec_0200e804 v;
    UnkHash_0200e804 h1;
    UnkHash_0200e804 h2;
    s32 type;

    Entity_Init(o);
    o->f50 = 0xacbe93e0;
    type = gTrackTable->tab[gTrackTable->cur].type;
    if (type == 1) {
        sprintf(buf, data_02103e24, Rand32_w13(&gRandom, 7) + 1);
        o->f50 = 0x65394dad;
    } else if (type == 0 || type == 5 || type == 4 || type == 9) {
        STD_CopyString(buf, data_02103e2c);
        o->f50 = 0xacbe93e0;
    } else if (type == 6 || type == 10) {
        STD_CopyString(buf, data_02103e34);
        o->f50 = 0xe5a9dc40;
    } else if (type == 3) {
        STD_CopyString(buf, data_02103e3c);
        o->f50 = 0xc9dbd4b0;
    } else if (type == 2 || type == 8) {
        STD_CopyString(buf, data_02103e40);
        o->f50 = 0x3bc0714b;
    } else {
        STD_CopyString(buf, data_02103e34);
        o->f50 = 0xe5a9dc40;
    }
    h1.v = NameHash_FromString(&h1, data_02103e48);
    ResourceManager_LoadPackage(gResourceManager, h1, data_02103e50);
    h2.v = NameHash_FromString(&h2, data_02103e48);
    Entity_LoadModel(o, h2, buf, 1);
    RenderList_Add(gRenderList, o->f40, 1);
    o->f40->f44 = 0x333;
    SetFlags_0200e804(o->f40, 0, 1);
    o->f40->fe = 0;
    o->f54 = sCollectibleCount * 4000;
    sCollectibleCount++;
    v.x = 0x1800;
    v.y = 0x1800;
    v.z = 0x1800;
    VecCopy_0200e804((UnkVec_0200e804 *)&v, &o->scale);
    return TRUE;
}

#pragma thumb reset
