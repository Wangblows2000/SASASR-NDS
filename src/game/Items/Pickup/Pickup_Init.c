// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHash_02018aa8 { u32 v; };

typedef struct { s32 x, y, z; } UnkVec_02018aa8;

typedef struct {
    u8 pad0[0xe];
    u8 fe;
    u8 padf[0x40 - 0xf];
    u8 f40;
    u8 f41;
    u8 pad42[2];
    s32 f44;
} UnkSub40_02018aa8;

typedef struct {
    u8 pad0[0x1c];
    UnkVec_02018aa8 f1c;
    u8 pad28[0x4c - 0x28];
    u16 f4c;
    u8 pad4e[2];
    s32 f50;
} UnkSub4c_02018aa8;

typedef struct {
    u8 pad0[0x40];
    UnkSub40_02018aa8 *f40;
    u8 pad44[0x4c - 0x44];
    UnkSub4c_02018aa8 *f4c;
    u8 pad50[0x84 - 0x50];
    s32 f84;
} UnkStruct_02018aa8;

extern "C" {

extern u8 *gGameData;
extern void *gRace;
extern void *gRenderList;
extern void *gResourceManager;
extern char data_02104814[];
extern u8 data_0210481c[];
extern u8 data_0210482c[];

void Entity_Init(UnkStruct_02018aa8 *);
void Race_AddPickup(void *, UnkStruct_02018aa8 *);
u32 NameHash_FromString(UnkHash_02018aa8 *h, const char *s);
void ResourceManager_LoadPackage(void *, UnkHash_02018aa8, void *);
void Entity_LoadModel(UnkStruct_02018aa8 *, UnkHash_02018aa8, void *, s32);
void RenderList_Add(void *, UnkSub40_02018aa8 *, s32);
void Entity_CreateShadow(UnkStruct_02018aa8 *);

static inline void SetVec(UnkSub4c_02018aa8 *d, const s32 *s)
{
    d->f1c.x = s[0];
    d->f1c.y = s[1];
    d->f1c.z = s[2];
}

static inline void SetScale(UnkStruct_02018aa8 *p, s32 s)
{
    UnkVec_02018aa8 v;
    v.x = s;
    v.y = s;
    v.z = s;
    SetVec(p->f4c, (s32 *)&v);
}

BOOL Pickup_Init(UnkStruct_02018aa8 *p)
{
    UnkHash_02018aa8 h1;
    UnkHash_02018aa8 h2;
    UnkSub4c_02018aa8 *q;

    Entity_Init(p);
    if (*(s32 *)(gGameData + 0xb18) == 0) {
        return FALSE;
    }
    Race_AddPickup(gRace, p);
    h1.v = NameHash_FromString(&h1, data_02104814);
    ResourceManager_LoadPackage(gResourceManager, h1, data_0210481c);
    h2.v = NameHash_FromString(&h2, data_02104814);
    Entity_LoadModel(p, h2, data_0210482c, 1);
    RenderList_Add(gRenderList, p->f40, 1);
    p->f40->f44 = 0x11f;
    {
        UnkSub40_02018aa8 *s = p->f40;
        s->f40 = 0;
        s->f41 = 0;
    }
    p->f40->fe = 1;
    p->f84 = 0;
    Entity_CreateShadow(p);
    q = p->f4c;
    q->f4c = 0;
    q->f50 = 0xc;
    SetScale(p, 0xc000);
    return TRUE;
}

}

#pragma thumb reset
