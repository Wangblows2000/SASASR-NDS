// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

#define ABS_0201f070(x) ((x) < 0 ? -(x) : (x))
#define MAX_0201f070(a, b) ((a) >= (b) ? (a) : (b))

typedef struct { fx32 x, y, z; } Vec_0201f070;

struct Key_0201f070 {
    s32 v;
    Key_0201f070() {}
    bool operator==(const Key_0201f070 &o) const { return v == o.v; }
};

struct Fx_0201f070 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void Start(s32 a);
    Vec_0201f070 f4;
    u8 pad10[0x49 - 0x10];
    u8 f49;
    u8 pad4a[0x50 - 0x4a];
    void *f50;
    u8 pad54[0x90 - 0x54];
    s32 f90;
    s32 f94;
    u8 pad98[0xa0 - 0x98];
    s32 fa0;
    s32 fa4;
    s32 fa8;
};

struct Item_0201f070 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Key_0201f070 GetKey();
    Vec_0201f070 f4;
    u8 pad10[0xc8 - 0x10];
    s32 fc8;
    u8 padcc[0x151 - 0xcc];
    u8 f151;
};

typedef struct {
    u8 pad0[4];
    Vec_0201f070 f4;
    u8 pad10[0x810 - 0x10];
    u8 f810;
} Racer_0201f070;

typedef struct {
    u8 pad[0xc];
    s32 fc;
    s32 f10;
} Data_0201f070;

extern "C" {
extern Data_0201f070 sProjectileTuning;
extern Fx_0201f070 **data_027e0068;
extern u8 *gRace;
extern Racer_0201f070 *gRacers[];
extern u8 *gGameData;
extern u8 *data_027e0060;
extern u32 sTrapTypeHashGuard;
extern Key_0201f070 sTrapTypeHash;
extern char data_02104aa8[];
u32 NameHash_FromString(Key_0201f070 *k, const char *s);
void Projectile_Launch(Fx_0201f070 *fx, void *owner, s32 type, s32 a3, s32 a4, s32 a5, u8 a6, s32 a7);
void Projectile_InitModel(Fx_0201f070 *fx);
BOOL Segment_IntersectsSphere(Vec_0201f070 *a, s32 r, s32 a1, Vec_0201f070 *b, s32 c);
BOOL Trap_OnProjectileHit(Item_0201f070 *it, Fx_0201f070 *o);
void Projectile_HitRacer(Fx_0201f070 *o, Racer_0201f070 *r);
void Projectile_Explode(Fx_0201f070 *o, BOOL flag);
void Projectile_CheckHits(Fx_0201f070 *o, s32 a1);
}

#pragma thumb on

static inline void Spawn_0201f070(void *owner, s32 type)
{
    s32 i;
    Fx_0201f070 *fx;
    Fx_0201f070 **tab = data_027e0068;
    for (i = 0; i < 12; i++) {
        fx = tab[i];
        if (!fx->f49) {
            Projectile_Launch(fx, owner, type, 0, 0, 0, *((u8 *)owner + 0xc58), 0);
            Projectile_InitModel(fx);
            fx->Start(1);
            break;
        }
    }
}

static inline Key_0201f070 StaticKey_0201f070(void)
{
    if (!(sTrapTypeHashGuard & 1)) {
        sTrapTypeHash.v = NameHash_FromString(&sTrapTypeHash, data_02104aa8);
        sTrapTypeHashGuard |= 1;
    }
    return sTrapTypeHash;
}

void Projectile_CheckHits(Fx_0201f070 *o, s32 a1)
{
    s32 i;
    Racer_0201f070 *r;
    s32 dx, dy, dz, d;
    Item_0201f070 *it;

    if (sProjectileTuning.f10 == o->fa4) {
        return;
    }
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        r = gRacers[i];
        if (!r->f810) {
            continue;
        }
        if (r == o->f50 && o->f94 != 0) {
            continue;
        }
        dx = o->f4.x - r->f4.x;
        dx = ABS_0201f070(dx);
        dy = o->f4.y - r->f4.y;
        dy = ABS_0201f070(dy);
        dz = o->f4.z - r->f4.z;
        dz = ABS_0201f070(dz);
        d = MAX_0201f070(dx, MAX_0201f070(dy, dz));
        if (o->fa4 <= d) {
            continue;
        }
        if (o->fa8 <= sProjectileTuning.fc) {
            Projectile_HitRacer(o, r);
        } else {
            Projectile_Explode(o, 1);
        }
        if (o->f90 == 5) {
            continue;
        }
        if (o->fa0 == 15) {
            continue;
        }
        o->Start(0);
        break;
    }
    if (!o->f49) {
        return;
    }
    if (!*(gGameData + 0xbcb)) {
        return;
    }
    for (i = 0; i < *(s32 *)(data_027e0060 + 0x648); i++) {
        it = ((Item_0201f070 **)(data_027e0060 + 0x248))[i];
        if (!(it->GetKey() == StaticKey_0201f070())) {
            continue;
        }
        if (it->f151) {
            continue;
        }
        if (!Segment_IntersectsSphere(&it->f4, o->fa4, a1, &o->f4, it->fc8)) {
            continue;
        }
        if (!Trap_OnProjectileHit(it, o)) {
            continue;
        }
        Spawn_0201f070(o, 0x22);
        o->Start(0);
        return;
    }
}
#pragma thumb reset
