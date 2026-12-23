// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>
#include <w13/rand.h>

struct UnkEnt_02104b00 {
    s32 id;
    u32 f4;
    fx32 f8;
    u8 padc[0x24 - 0xc];
    UnkStruct_Handle4 f24;
};

struct UnkVec_0201cccc {
    fx32 x;
    fx32 y;
    fx32 z;
    UnkVec_0201cccc() {}
    UnkVec_0201cccc(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    UnkVec_0201cccc(const UnkVec_0201cccc &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkId_0201cccc {
    u32 v;
    UnkId_0201cccc() {}
    u32 Get() const { return v; }
};

struct UnkG_02104a24 {
    u8 pad0[0x7c];
    u32 f7c;
};

struct UnkSub_0201cccc {
    u8 pad0[0xd];
    u8 fd;
};

struct UnkSlot_0201cccc {
    UnkSub_0201cccc *p;
    u32 f4;
};

struct UnkAnm_0201cccc {
    u8 pad0[0x14];
    UnkSlot_0201cccc *slots;
    u32 cur;
};

struct UnkOwner_0201cccc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual UnkId_0201cccc GetId();
    u8 pad4[0xa80 - 4];
    UnkRand_w13 rng;
    u32 Rand(u32 max) {
        rng.x = rng.mul * rng.x + rng.add;
        if (max == 0) {
            return (u32)(rng.x >> 32);
        }
        return (u32)(((rng.x >> 32) * max) >> 32);
    }
};

struct UnkObj_0201cccc {
    u8 pad0[0x34];
    fx32 f34;
    fx32 f38;
    fx32 f3c;
    UnkAnm_0201cccc *f40;
    u8 pad44[0x50 - 0x44];
    UnkOwner_0201cccc *f50;
    u8 pad54[0x58 - 0x54];
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u8 f68;
    u8 pad69[0x6c - 0x69];
    void *f6c;
    u8 pad70[0x88 - 0x70];
    u32 f88;
    u8 pad8c[0x94 - 0x8c];
    u32 f94;
    u8 pad98[0xa0 - 0x98];
    s32 fa0;
    u8 pada4[0xac - 0xa4];
    s32 fac;
    u8 padb0[0xcc - 0xb0];
    u32 fcc;
    s32 fd0;
};

extern "C" {
extern UnkEnt_02104b00 sProjectileTypes[];
extern char data_02104e48[];
extern UnkG_02104a24 sProjectileTuning;
extern UnkRand_w13 gRandom;
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
u32 ModelAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);
void Model_AttachAnim(UnkAnm_0201cccc *a, u32 *v);
void Trail_Reset(void *p);
}

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void Spin(UnkObj_0201cccc *o) {
    BOOL neg;
    if (o->f50 != NULL) {
        u32 id = o->f50->GetId().Get();
        if (id == sProjectileTuning.f7c) {
            o->fac = o->f50->Rand(0x200);
            neg = (o->f50->Rand(100) > 50) ? TRUE : FALSE;
        } else {
            o->fac = Rand32_w13(&gRandom, 0x200);
            neg = (Rand32_w13(&gRandom, 100) > 50) ? TRUE : FALSE;
        }
        if (o->fa0 == 10) {
            o->fac += 0x400;
        } else {
            o->fac += 0x200;
        }
        if (neg) {
            o->fac = -o->fac;
        }
    }
}

#pragma thumb on
extern "C" void Projectile_InitModel(UnkObj_0201cccc *o) {
    UnkEnt_02104b00 *e;
    int i;
    s32 key;
    u32 r;

    o->f88 = 0;
    o->f94 = 0x78;
    o->fcc = 0;
    key = o->fa0;
    for (i = 0; i < 0x15; i++) {
        if (key == sProjectileTypes[(u32)i].id) {
            e = &sProjectileTypes[i];
            goto found;
        }
    }
    e = 0;
found:
    {
        UnkVec_0201cccc sc(e->f8, e->f8, e->f8);
        *(UnkVec_0201cccc *)&o->f34 = *(UnkVec_0201cccc *)&sc;
    }
    o->f40->cur = e->f4;
    o->f40->slots[o->f40->cur].p->fd = 1;
    Trail_Reset(o->f6c);
    if (e->f24.v != -1) {
        r = ModelAnim_Load(Hash(data_02104e48), e->f24, None(), 1);
        o->f58 = r;
        o->f5c = 0;
        o->f60 = 0x1000;
        o->f64 = r;
        o->f68 = 1;
        Model_AttachAnim(o->f40, &o->f5c);
        o->fd0 = 0;
    } else {
        o->fd0 = -1;
    }
    Spin(o);
}
#pragma thumb reset
