// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02033064 {
    u32 v;
};

struct Obj_02033064 {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x40];
    Hash_02033064 key;
};

struct Self_02033064 {
    void *vtbl;
    u8 pad4[0x50];
    Obj_02033064 *a[32];
    Obj_02033064 *b[32];
    s32 count;
    u8 pad158[0x10];
    void *f168;
    u8 pad16c[0x28];
    Obj_02033064 *f194;
    u8 pad198[0x265c - 0x198];
    Obj_02033064 *objs[48];
    s32 numObjs;
};

extern "C" {
extern u8 Track_vtable[];
extern s32 gCollisionTrack;
extern s32 *gTrackTable;
extern const char data_0210702c[];
extern Hash_02033064 sTrackPackageKey;
extern void *gResourceManager;
extern const char data_02106fe4[];
extern void *data_027e0060;

u32 NameHash_FromString(Hash_02033064 *, const char *);
s32 ResourceManager_ReleaseResource(void *, Hash_02033064, Hash_02033064);
void EntityManager_DestroyEntity(void *, Hash_02033064);
void ResourceManager_UnloadPackage(void *, Hash_02033064);
void _ZdaPv(void *);
void *Entity_dtorBase(void *);
void _ZdlPv(void *);
Self_02033064 *Track_deletingDtor(Self_02033064 *self);
}

#pragma thumb on

static inline Hash_02033064 MakeHash_02033064(const char *s)
{
    Hash_02033064 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline Hash_02033064 GetKey_02033064(Obj_02033064 *o)
{
    Hash_02033064 h;
    h.v = o->key.v;
    return h;
}

static inline void Delete_02033064(Obj_02033064 *o)
{
    if (o != 0) {
        o->f1();
    }
}

Self_02033064 *Track_deletingDtor(Self_02033064 *self)
{
    s32 i;

    self->vtbl = Track_vtable;
    gCollisionTrack = 0;
    *gTrackTable = -1;
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02033064(data_0210702c));
    ResourceManager_ReleaseResource(gResourceManager, sTrackPackageKey, MakeHash_02033064(data_02106fe4));
    for (i = 0; i < self->numObjs; i++) {
        EntityManager_DestroyEntity(data_027e0060, GetKey_02033064(self->objs[i]));
    }
    for (i = 0; i < self->count; i++) {
        Delete_02033064(self->a[i]);
        Delete_02033064(*(Obj_02033064 **)((u8 *)self->b + i * 4));
    }
    Delete_02033064(self->f194);
    ResourceManager_UnloadPackage(gResourceManager, sTrackPackageKey);
    _ZdaPv(self->f168);
    self->f168 = 0;
    Entity_dtorBase(self);
    _ZdlPv(self);
    return self;
}

#pragma thumb reset
