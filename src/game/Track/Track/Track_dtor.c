// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02032f64 {
    u32 v;
};

struct Obj_02032f64 {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x40];
    Hash_02032f64 key;
};

struct Self_02032f64 {
    void *vtbl;
    u8 pad4[0x50];
    Obj_02032f64 *a[32];
    Obj_02032f64 *b[32];
    s32 count;
    u8 pad158[0x10];
    void *f168;
    u8 pad16c[0x28];
    Obj_02032f64 *f194;
    u8 pad198[0x265c - 0x198];
    Obj_02032f64 *objs[48];
    s32 numObjs;
};

extern "C" {
extern u8 Track_vtable[];
extern s32 gCollisionTrack;
extern s32 *gTrackTable;
extern const char data_0210702c[];
extern Hash_02032f64 sTrackPackageKey;
extern void *gResourceManager;
extern const char data_02106fe4[];
extern void *data_027e0060;

u32 NameHash_FromString(Hash_02032f64 *, const char *);
s32 ResourceManager_ReleaseResource(void *, Hash_02032f64, Hash_02032f64);
void EntityManager_DestroyEntity(void *, Hash_02032f64);
void ResourceManager_UnloadPackage(void *, Hash_02032f64);
void _ZdaPv(void *);
void *Entity_dtorBase(void *);
Self_02032f64 *Track_dtor(Self_02032f64 *self);
}

#pragma thumb on

static inline Hash_02032f64 MakeHash_02032f64(const char *s)
{
    Hash_02032f64 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline Hash_02032f64 GetKey_02032f64(Obj_02032f64 *o)
{
    Hash_02032f64 h;
    h.v = o->key.v;
    return h;
}

static inline void Delete_02032f64(Obj_02032f64 *o)
{
    if (o != 0) {
        o->f1();
    }
}

Self_02032f64 *Track_dtor(Self_02032f64 *self)
{
    s32 i;

    self->vtbl = Track_vtable;
    gCollisionTrack = 0;
    *gTrackTable = -1;
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02032f64(data_0210702c));
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02032f64(data_02106fe4));
    for (i = 0; i < self->numObjs; i++) {
        EntityManager_DestroyEntity(data_027e0060, GetKey_02032f64(self->objs[i]));
    }
    for (i = 0; i < self->count; i++) {
        Delete_02032f64(self->a[i]);
        Delete_02032f64(*(Obj_02032f64 **)((u8 *)self->b + i * 4));
    }
    Delete_02032f64(self->f194);
    ResourceManager_UnloadPackage(gResourceManager, sTrackPackageKey);
    _ZdaPv(self->f168);
    self->f168 = 0;
    Entity_dtorBase(self);
    return self;
}

#pragma thumb reset
