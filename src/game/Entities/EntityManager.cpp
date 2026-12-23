// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"
#include "game/Entities/EntityManager.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Effects/WeatherParticles.h"
#include "game/Entities/Entity.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/std/std_string.h"

typedef struct Mtx33_0200f2e4 Mtx33_0200f2e4;
typedef struct Prop_0200f2e4 Prop_0200f2e4;
typedef struct Rec_0200f2e4 Rec_0200f2e4;

struct Mtx33_0200f2e4 {
    fx32 m[9];
};

struct Rec_0200f2e4 {
    u32 key;
    s32 id;
    s32 group;
    VecFx32 pos;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 nprops;
};

struct Prop_0200f2e4 {
    u32 key;
    s32 type;
};

#pragma thumb on

UnkStruct_0200f130 *EntityManager_ctor(UnkStruct_0200f130 *p) {
    NameHash tmp;
    UnkEntry_0200f130 *e;
    p->name.hash = NameHash_FromString(&tmp, (const s8 *)data_02103f44);
    e = p->entries;
    do {
        e->id = -1;
        e++;
    } while (e < p->entries + 48);
    p->f244 = 0;
    p->f648 = 0;
    p->f64c = 0;
    return p;
}

#pragma thumb reset

struct Hash_0200f174 {
    u32 v;
    bool operator==(const Hash_0200f174 &o) const { return v == o.v; } /* bool, not BOOL */
};

struct Item_0200f174 {
    virtual void v0();
    virtual void Delete();
    virtual void v2();
    virtual BOOL Init(void *arg);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual BOOL Check();
    u8 pad4[0x44 - 4];
    s32 id;
};

struct Ent_0200f174 {
    Hash_0200f174 key;
    Item_0200f174 *(*create)(void);
    u32 f8;
    Hash_0200f174 GetKey() const { return key; }
};

struct Factory_0200f174_EntityManager_CreateEntity {
    s32 nextId;
    Ent_0200f174 ents[48];
    s32 nEnts;
    Item_0200f174 *items[256];
    s32 nItems;
};

static inline s32 Find_0200f174(Factory_0200f174_EntityManager_CreateEntity *o, const Hash_0200f174 &key)
{
    s32 i;
    for (i = 0; i < o->nEnts; i++) {
        if (o->ents[i].GetKey() == key) {
            return i;
        }
    }
    return -1;
}

#pragma thumb on

Item_0200f174 *EntityManager_CreateEntity(Factory_0200f174_EntityManager_CreateEntity *o, Hash_0200f174 key, Id_0200f174 id, void *arg)
{
    s32 i = Find_0200f174(o, key);
    Id_0200f174 d = id;
    Item_0200f174 *it;

    if (d.v == -1) {
        d.v = o->nextId++;
    }
    it = o->ents[i].create();
    it->id = d.v;
    if (it->Init(arg)) {
        o->items[o->nItems] = it;
        o->nItems++;
    } else {
        if (it != 0) {
            it->Delete();
        }
        it = 0;
    }
    if (it != 0 && !it->Check()) {
        o->nItems--;
        if (o->items[o->nItems] != 0) {
            o->items[o->nItems]->Delete();
        }
        return 0;
    }
    return it;
}

struct UnkStruct_0200f23c_Obj {
    virtual void f0();
    virtual void f1();
    u8 unk4[0x40];
    u32 key;
};

static inline void RemoveAt_0200f23c(EntityManager *s, s32 i) {
    UnkStruct_0200f23c_Obj *obj = (UnkStruct_0200f23c_Obj *)s->objects[i];
    s->objects[i] = s->objects[(u32)(s->count - 1)];
    s->count--;
    if (obj != 0) {
        obj->f1();
    }
}

extern "C" void EntityManager_DestroyEntity(EntityManager *s, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkStruct_0200f23c_Obj *o = (UnkStruct_0200f23c_Obj *)s->objects[i];
        if (o->key == key.v) {
            RemoveAt_0200f23c(s, i);
            return;
        }
    }
}

#pragma thumb reset

extern "C" {

/* 4-byte handle passed by value (CW spills it and loads through its address). */

}

#pragma thumb on

struct UnkStruct_0200f29c_Obj {
    virtual void f0();
    virtual void f1();
    u8 unk4[0x40];
    u32 key;
};

static inline void RemoveAt_0200f29c(EntityManager *s, s32 i) {
    UnkStruct_0200f29c_Obj *obj = (UnkStruct_0200f29c_Obj *)s->objects[i];
    s->objects[i] = s->objects[s->count - 1];
    s->count--;
    if (obj != 0) {
        obj->f1();
    }
}

extern "C" void EntityManager_DestroyAll(EntityManager *s) {
    while (s->count != 0) {
        RemoveAt_0200f29c(s, 0);
    }
}

struct Obj_0200f2e4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3(int);
    virtual void v4();
    virtual void v5();
    virtual void v6(u32, s32);
    virtual void v7(u32, s32);
    virtual void v8(u32, void *);
    virtual void v9(u32, u16);
    virtual void v10(u32, s32);
    virtual void v11(u32, BOOL);
    virtual void v12(u32, const char *);
    virtual BOOL v13();
    VecFx32 pos;
    Mtx33_0200f2e4 rot;
    u8 pad34[0x10];
    s32 f44;
};

extern "C" {

static inline fx32 DegToRad(s32 deg) {
    return (fx32)((0x0477d1a9ULL * deg + 0x80000000ULL) >> 32);
}

static inline u16 RadToIdx(fx32 rad) {
    return (u16)((0x28be60db9391ULL * rad + 0x80000000000ULL) >> 44);
}

/* The u32 cast keeps a (dead) 4-byte stack slot for `rad`, as in the original. */
#define ROT(func, mtx, deg) { \
    fx32 rad; \
    u16 a; \
    *(u32 *)&rad = DegToRad(deg); \
    a = RadToIdx(rad); \
    func(mtx, FX_SinCosTable_[(a >> 4) * 2], FX_SinCosTable_[(a >> 4) * 2 + 1]); \
}

static inline s32 FindEnt(EntityManager *s, u32 key) {
    s32 i;
    for (i = 0; i < s->typeCount; i++) {
        u32 k = s->types[i].name.hash;
        if (k == key) return i;
    }
    return -1;
}

#pragma opt_dead_assignments off
void EntityManager_LoadEntities(EntityManager *self, UnkStruct_Handle4 h1, UnkStruct_Handle4 h2, void (*cb)(Obj_0200f2e4 *), s32 group) {
    Mtx33_0200f2e4 m;
    Mtx33_0200f2e4 t;
    Mtx33_0200f2e4 ident;
    s32 *data;
    s32 n;
    s32 k;
    u8 *p;
    Rec_0200f2e4 *rec;
    Obj_0200f2e4 *obj;
    Prop_0200f2e4 *hdr;
    s32 idx;
    s32 uid;
    s32 j;

    if (!((BOOL (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4))ResourceManager_HasResource)(gResourceManager, h1, h2)) return;
    gHeapUseTemp = 1;
    data = ((s32 * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4))ResourceManager_GetResource)(gResourceManager, h1, h2);
    gHeapUseTemp = 0;
    n = data[0];
    p = (u8 *)(data + 1);
    k = 0;
    if (k < n) {
    ident = (*(Mtx33_0200f2e4 *)&kMtx33Identity);
    do {
        rec = (Rec_0200f2e4 *)p;
        idx = FindEnt(self, rec->key);
        if (rec->group == group || (idx >= -1 && self->types[idx].isAlwaysLoaded != 0)) {
            uid = rec->id;
            if (uid == -1) {
                uid = self->nextId++;
            }
            obj = (Obj_0200f2e4 *)self->types[idx].create();
            obj->f44 = uid;
            if (obj->v3(0)) {
                self->objects[self->count] = (Entity *)obj;
                self->count++;
            } else {
                if (obj != NULL) obj->v1();
                obj = 0;
            }
            if (obj != NULL) {
                obj->pos = rec->pos;
                m = ident;
                if (rec->rx != 0) {
                    ROT(((void (*)(Mtx33_0200f2e4 *, fx16, fx16))MTX_RotX33_), &m, rec->rx)
                }
                if (rec->ry != 0) {
                    ROT(((void (*)(Mtx33_0200f2e4 *, fx16, fx16))MTX_RotY33_), &t, rec->ry)
                    MTX_Concat33((const Mtx33_020ccb70 *)&m, (const Mtx33_020ccb70 *)&t, (Mtx33_020ccb70 *)&m);
                }
                if (rec->rz != 0) {
                    ROT(((void (*)(Mtx33_0200f2e4 *, fx16, fx16))MTX_RotZ33_), &t, rec->rz)
                    MTX_Concat33((const Mtx33_020ccb70 *)&m, (const Mtx33_020ccb70 *)&t, (Mtx33_020ccb70 *)&m);
                }
                obj->rot = m;
                p += sizeof(Rec_0200f2e4);
                for (j = 0; j < rec->nprops; j++) {
                    hdr = (Prop_0200f2e4 *)p;
                    p += 8;
                    switch (hdr->type) {
                    case 0:
                        obj->v6(hdr->key, *(s32 *)p);
                        p += 4;
                        break;
                    case 1:
                        obj->v7(hdr->key, *(s32 *)p);
                        p += 4;
                        break;
                    case 2:
                        obj->v8(hdr->key, p);
                        p += 12;
                        break;
                    case 3:
                        obj->v9(hdr->key, *(u16 *)p);
                        p += 4;
                        break;
                    case 4:
                        obj->v10(hdr->key, *(s32 *)p);
                        p += 4;
                        break;
                    case 5:
                        obj->v11(hdr->key, *(s32 *)p != 0);
                        p += 4;
                        break;
                    case 6:
                        obj->v12(hdr->key, (const char *)p);
                        p = (u8 *)((u32)(p + (STD_GetStringLength((const char *)p) + 1)) + 3 & ~3);
                        break;
                    }
                }
                if (!obj->v13()) {
                    Obj_0200f2e4 *o2 = (Obj_0200f2e4 *)self->objects[--self->count];
                    if (o2 != NULL) o2->v1();
                } else if (cb != NULL) {
                    cb(obj);
                }
                continue;
            }
        }
        p += sizeof(Rec_0200f2e4);
        for (j = 0; j < rec->nprops; j++) {
            hdr = (Prop_0200f2e4 *)p;
            p += 8;
            switch (hdr->type) {
            case 0:
                p += 4;
                break;
            case 1:
                p += 4;
                break;
            case 2:
                p += 12;
                break;
            case 3:
                p += 4;
                break;
            case 4:
                p += 4;
                break;
            case 5:
                p += 4;
                break;
            case 6:
                p = (u8 *)((u32)(p + (STD_GetStringLength((const char *)p) + 1)) + 3 & ~3);
                break;
            }
        }
    } while (++k < n);
    }
    ((void (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4))ResourceManager_ReleaseResource)(gResourceManager, h1, h2);
}
#pragma opt_dead_assignments reset
}

#pragma thumb reset

extern "C" {

/* 4-byte handle passed by value (CW spills it and loads through its address). */

}

#pragma thumb on

struct UnkStruct_0200f69c_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    u8 unk4[0x40];
    u32 key;
    u8 unk48;
    u8 active;
};

extern "C" void EntityManager_Update(EntityManager *s) {
    s32 i;
    if (s->isPaused == 1) {
        return;
    }
    for (i = 0; i < s->count; i++) {
        UnkStruct_0200f69c_Obj *o = (UnkStruct_0200f69c_Obj *)s->objects[i];
        if (o->active) {
            o->f2();
        }
    }
}

struct UnkStruct_0200f6dc_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    u8 unk4[0x40];
    u32 key;
    u8 unk48;
    u8 active;
};

extern "C" UnkStruct_0200f6dc_Obj *EntityManager_FindById(EntityManager *s, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkStruct_0200f6dc_Obj *o = (UnkStruct_0200f6dc_Obj *)s->objects[i];
        if (o->key == key.v) {
            return o;
        }
    }
    return 0;
}

struct UnkStruct_0200f718_Type {
    u32 v;
    UnkStruct_0200f718_Type() {}
    UnkStruct_0200f718_Type(const UnkStruct_0200f718_Type &o) : v(o.v) {}
    bool operator==(const UnkStruct_Handle4 &h) const { return v == h.v; }
};

struct UnkStruct_0200f718_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void GetTypeHash();
    UnkStruct_0200f718_Type GetType() { UnkStruct_0200f718_Type r; ((void (*)(UnkStruct_0200f718_Type *, void *))(*(void ***)this)[4])(&r, this); return r; }
};

struct UnkStruct_0200f718_EntityManager_FindFirstByType {
    u8 unk0[0x248];
    UnkStruct_0200f718_Obj *objs[256];
    s32 count;
};

extern "C" UnkStruct_0200f718_Obj *EntityManager_FindFirstByType(UnkStruct_0200f718_EntityManager_FindFirstByType *s, UnkStruct_Handle4 type) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        if (s->objs[i]->GetType() == type) {
            return s->objs[i];
        }
    }
    return 0;
}

#pragma thumb reset

extern "C" {

/* 4-byte handle passed by value (CW spills it and loads through its address). */

}

#pragma thumb on

struct UnkStruct_0200f778_Type {
    u32 v;
    UnkStruct_0200f778_Type() {}
    UnkStruct_0200f778_Type(const UnkStruct_0200f778_Type &o) : v(o.v) {}
    bool operator==(const UnkStruct_0200f778_Type &h) const { return v == h.v; }
};

struct UnkStruct_0200f778_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void GetTypeHash();
    UnkStruct_0200f778_Type GetType() { UnkStruct_0200f778_Type r; ((void (*)(UnkStruct_0200f778_Type *, void *))(*(void ***)this)[4])(&r, this); return r; }
};

struct UnkStruct_0200f778_EntityManager_FindNextByType {
    u8 unk0[0x248];
    UnkStruct_0200f778_Obj *objs[256];
    s32 count;
};

extern "C" UnkStruct_0200f778_Obj *EntityManager_FindNextByType(UnkStruct_0200f778_EntityManager_FindNextByType *s, UnkStruct_0200f778_Obj *cur) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        if (s->objs[i] == cur) {
            break;
        }
    }
    UnkStruct_0200f778_Type type = cur->GetType();
    for (i++; i < s->count; i++) {
        if (s->objs[i]->GetType() == type) {
            return s->objs[i];
        }
    }
    return 0;
}

#pragma thumb reset

