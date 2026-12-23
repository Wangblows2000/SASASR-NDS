// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_0201eed4;

struct Key_0201eed4 {
    s32 v;
    Key_0201eed4() {}
    bool operator==(const Key_0201eed4 &o) const { return v == o.v; }
};

struct Fx_0201eed4 {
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
    u8 pad4[0x49 - 4];
    u8 f49;
};

struct Owner_0201eed4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Key_0201eed4 GetKey();
};

struct UnkStruct_0201eed4;

struct Hit_0201eed4 {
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
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual BOOL Check(u8 *r, UnkStruct_0201eed4 *o);
};

typedef struct {
    u8 pad0[0x60];
    Hit_0201eed4 *f60;
} Ctx_0201eed4;

struct UnkStruct_0201eed4 {
    u8 pad0[4];
    Vec_0201eed4 f4;
    u8 pad10[0x50 - 0x10];
    Owner_0201eed4 *f50;
    u8 pad54[0x90 - 0x54];
    s32 f90;
    u8 pad94[0xa0 - 0x94];
    s32 fa0;
    u8 pada4[0xa8 - 0xa4];
    s32 fa8;
    u8 padac[0xdd - 0xac];
    u8 fdd;
    u8 fde;
};

typedef struct {
    u8 pad[0x14];
    s32 f14;
    u8 pad18[0x7c - 0x18];
    Key_0201eed4 f7c;
} Data_0201eed4;

#define R32_0201eed4(r, off) (*(s32 *)((r) + (off)))

extern "C" {
extern Data_0201eed4 sProjectileTuning;
extern Fx_0201eed4 **data_027e0068;
extern Ctx_0201eed4 *gRace;
extern void *gAudioManager;
void Projectile_Launch(Fx_0201eed4 *fx, void *owner, s32 type, s32 a3, s32 a4, s32 a5, u8 a6, s32 a7);
void Projectile_InitModel(Fx_0201eed4 *fx);
void AudioManager_PlayEffect3D(void *mgr, u32 id, Vec_0201eed4 *pos);
BOOL Racer_IsInvulnerable(u8 *r);
void Racer_AddTripleShotVictim(Owner_0201eed4 *a, u8 *r, u8 b);
void Racer_SpinOutLight(u8 *r);
void Racer_FlipOut(u8 *r);
void Racer_SpinOutHeavy(u8 *r);
void Racer_CreditProjectileHit(Owner_0201eed4 *a, u8 *r, UnkStruct_0201eed4 *o);
void Racer_SetHitImmunity(u8 *r, s32 v);
void Projectile_HitRacer(UnkStruct_0201eed4 *o, u8 *r);
}

#pragma thumb on

static inline void Spawn_0201eed4(void *owner, s32 type)
{
    s32 i;
    Fx_0201eed4 **tab = data_027e0068;
    Fx_0201eed4 *fx;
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

void Projectile_HitRacer(UnkStruct_0201eed4 *o, u8 *r)
{
    Vec_0201eed4 v;
    Vec_0201eed4 v2;
    s32 n;
    s32 t;

    if (sProjectileTuning.f14 == o->fa8) {
        Spawn_0201eed4(o, 0x22);
        v = o->f4;
        AudioManager_PlayEffect3D(gAudioManager, 0xb5bf0982, &v);
    }
    if (Racer_IsInvulnerable(r)) {
        return;
    }
    n = R32_0201eed4(r, 0x94c);
    if (n > 0) {
        if (o->fa0 == 15) {
            return;
        }
        if (n > 16) {
            n = 16;
        }
        R32_0201eed4(r, 0x94c) = n;
        return;
    }
    if (!gRace->f60->Check(r, o)) {
        if (o->fdd) {
            Racer_AddTripleShotVictim(o->f50, r, o->fde);
        }
        t = o->fa0;
        if (t == 10) {
            R32_0201eed4(r, 0x954) = 300;
            v2 = o->f4;
            AudioManager_PlayEffect3D(gAudioManager, 0x7bd68322, &v2);
            if (R32_0201eed4(r, 0x834) == 1) {
                Racer_SpinOutLight(r);
            }
        } else if (t == 15) {
            if (R32_0201eed4(r, 0x964) <= 0) {
                R32_0201eed4(r, 0x964) = 300;
                if (R32_0201eed4(r, 0x834) == 1) {
                    Racer_SpinOutLight(r);
                }
            }
        } else if (o->f90 == 4) {
            Racer_FlipOut(r);
        } else if (t == 0x17) {
            R32_0201eed4(r, 0x960) = 300;
        } else {
            Racer_SpinOutHeavy(r);
        }
    }
    if (o->f50->GetKey() == sProjectileTuning.f7c) {
        Racer_CreditProjectileHit(o->f50, r, o);
    }
    Racer_SetHitImmunity(r, 0xb4);
}
#pragma thumb reset
