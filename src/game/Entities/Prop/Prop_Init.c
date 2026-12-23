// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x78 - 0x14];
    void *f78;
} UnkRes_0201f440;

typedef struct {
    UnkStruct_Handle4 f0;
    const char *f4;
    void *f8;
    u32 fc;
    s32 f10;
    u8 f14;
    u8 pad15[3];
    s32 f18;
} UnkArg_0201f440;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0201f440 *f40;
    u8 pad44[0x50 - 0x44];
    UnkStruct_Handle4 f50;
    u8 f54;
    u8 pad55[3];
    s32 f58;
    u32 f5c;
    void *f60;
    s32 f64;
    void *f68;
} UnkStruct_0201f440;

extern "C" {

extern void *gAssetCache;
extern u32 gResourceManager;
extern void *gRenderList;
extern char data_02104f8c[];
extern char data_02104f94[];

void Entity_Init(UnkStruct_0201f440 *);
void Entity_BindModelTransform(UnkStruct_0201f440 *);
char *STD_CopyString(char *d, const char *s);
char *STD_ConcatenateString(char *d, const char *s);
void *ModelData_Load(UnkStruct_Handle4 a, char *b, u32 c, UnkStruct_Handle4 d, u8 e, u8 f);
UnkRes_0201f440 *Model_Create(void *);
void AssetCache_Release(void *, void *);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
BOOL ResourceManager_HasResource(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
void Model_CreateAnimPlayer(UnkRes_0201f440 *);
u32 ModelAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);
void AnimPlayer_SetDefault(void *, u32, s32, s32);
void AnimPlayer_SetFrame(void *, s32);
void *TexAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c);
void RenderList_Add(void *, UnkRes_0201f440 *, s32);

BOOL Prop_Init(UnkStruct_0201f440 *o, const UnkArg_0201f440 *a)
{
    char buf[0x100];
    void *r;

    Entity_Init(o);
    o->f50 = a->f0;
    o->f58 = a->f18;
    STD_CopyString(buf, a->f4);
    if (a->f8 == 0) {
        UnkStruct_Handle4 none0;
        none0.v = -1;
        r = ModelData_Load(o->f50, buf, a->fc, none0, 0, 0);
        o->f40 = Model_Create(r);
        if (r != 0) {
            AssetCache_Release(gAssetCache, r);
        }
    } else {
        o->f40 = Model_Create(a->f8);
    }
    Entity_BindModelTransform(o);
    STD_ConcatenateString(buf, data_02104f8c);
    {
        UnkStruct_Handle4 h1;
        UnkStruct_Handle4 h2;
        UnkStruct_Handle4 none;
        h1.v = NameHash_FromString(&h1, buf);
        if (ResourceManager_HasResource(gResourceManager, o->f50, h1)) {
            Model_CreateAnimPlayer(o->f40);
            none.v = -1;
            h2.v = NameHash_FromString(&h2, buf);
            o->f5c = ModelAnim_Load(o->f50, h2, none, 1);
            AnimPlayer_SetDefault(o->f40->f10, o->f5c, 0x1000, 0);
            AnimPlayer_SetFrame(o->f40->f10, o->f58);
        } else {
            o->f5c = 0;
        }
    }
    STD_CopyString(buf, a->f4);
    STD_ConcatenateString(buf, data_02104f94);
    {
        UnkStruct_Handle4 h3;
        UnkStruct_Handle4 h4;
        UnkStruct_Handle4 none;
        h3.v = NameHash_FromString(&h3, buf);
        if (ResourceManager_HasResource(gResourceManager, o->f50, h3)) {
            none.v = -1;
            h4.v = NameHash_FromString(&h4, buf);
            r = TexAnim_Load(o->f50, h4, none);
            o->f64 = 0;
            o->f60 = r;
            o->f68 = r;
            o->f40->f78 = &o->f64;
            o->f64 = o->f58;
        } else {
            o->f60 = 0;
        }
    }
    RenderList_Add(gRenderList, o->f40, a->f10);
    o->f54 = a->f14;
    return TRUE;
}

}

#pragma thumb reset
