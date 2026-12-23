// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

typedef struct {
    fx32 m[9];
} Mtx33_0200f2e4;

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_0200f2e4;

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
    Vec_0200f2e4 pos;
    Mtx33_0200f2e4 rot;
    u8 pad34[0x10];
    s32 f44;
};

typedef struct {
    u32 key;
    Obj_0200f2e4 *(*create)(void);
    u8 flag;
} Ent_0200f2e4;

typedef struct {
    s32 next;
    Ent_0200f2e4 ents[48];
    s32 cnt;
    Obj_0200f2e4 *objs[256];
    s32 nobj;
} Self_0200f2e4;

typedef struct {
    u32 key;
    s32 id;
    s32 group;
    Vec_0200f2e4 pos;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 nprops;
} Rec_0200f2e4;

typedef struct {
    u32 key;
    s32 type;
} Prop_0200f2e4;

extern "C" {
extern void *gResourceManager;
extern u8 gHeapUseTemp;
extern Mtx33_0200f2e4 kMtx33Identity;
extern s16 FX_SinCosTable_[];
BOOL ResourceManager_HasResource(void *, UnkStruct_Handle4, UnkStruct_Handle4);
s32 *ResourceManager_GetResource(void *, UnkStruct_Handle4, UnkStruct_Handle4);
void ResourceManager_ReleaseResource(void *, UnkStruct_Handle4, UnkStruct_Handle4);
void MTX_RotX33_(Mtx33_0200f2e4 *, fx16, fx16);
void MTX_RotY33_(Mtx33_0200f2e4 *, fx16, fx16);
void MTX_RotZ33_(Mtx33_0200f2e4 *, fx16, fx16);
void MTX_Concat33(const Mtx33_0200f2e4 *, const Mtx33_0200f2e4 *, Mtx33_0200f2e4 *);
u32 STD_GetStringLength(const char *);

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

static inline s32 FindEnt(Self_0200f2e4 *s, u32 key) {
    s32 i;
    for (i = 0; i < s->cnt; i++) {
        u32 k = s->ents[i].key;
        if (k == key) return i;
    }
    return -1;
}

#pragma opt_dead_assignments off
void EntityManager_LoadEntities(Self_0200f2e4 *self, UnkStruct_Handle4 h1, UnkStruct_Handle4 h2, void (*cb)(Obj_0200f2e4 *), s32 group) {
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

    if (!ResourceManager_HasResource(gResourceManager, h1, h2)) return;
    gHeapUseTemp = 1;
    data = ResourceManager_GetResource(gResourceManager, h1, h2);
    gHeapUseTemp = 0;
    n = data[0];
    p = (u8 *)(data + 1);
    k = 0;
    if (k < n) {
    ident = kMtx33Identity;
    do {
        rec = (Rec_0200f2e4 *)p;
        idx = FindEnt(self, rec->key);
        if (rec->group == group || (idx >= -1 && self->ents[idx].flag != 0)) {
            uid = rec->id;
            if (uid == -1) {
                uid = self->next++;
            }
            obj = self->ents[idx].create();
            obj->f44 = uid;
            if (obj->v3(0)) {
                self->objs[self->nobj] = obj;
                self->nobj++;
            } else {
                if (obj != NULL) obj->v1();
                obj = 0;
            }
            if (obj != NULL) {
                obj->pos = rec->pos;
                m = ident;
                if (rec->rx != 0) {
                    ROT(MTX_RotX33_, &m, rec->rx)
                }
                if (rec->ry != 0) {
                    ROT(MTX_RotY33_, &t, rec->ry)
                    MTX_Concat33(&m, &t, &m);
                }
                if (rec->rz != 0) {
                    ROT(MTX_RotZ33_, &t, rec->rz)
                    MTX_Concat33(&m, &t, &m);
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
                    Obj_0200f2e4 *o2 = self->objs[--self->nobj];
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
    ResourceManager_ReleaseResource(gResourceManager, h1, h2);
}
#pragma opt_dead_assignments reset
}

#pragma thumb reset
