// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

#define ABS_0201ed20(x) ((x) < 0 ? -(x) : (x))
#define MAX_0201ed20(a, b) ((a) >= (b) ? (a) : (b))

typedef struct { fx32 x, y, z; } Vec_0201ed20;

struct Fx_0201ed20 {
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

typedef struct {
    u8 pad0[4];
    Vec_0201ed20 f4;
    u8 pad10[0x810 - 0x10];
    u8 f810;
} Racer_0201ed20;

typedef struct {
    u8 pad0[4];
    Vec_0201ed20 f4;
    u8 pad10[0x50 - 0x10];
    Racer_0201ed20 *f50;
    u8 pad54[0xa0 - 0x54];
    s32 fa0;
    u8 pada4[0xa8 - 0xa4];
    s32 fa8;
} UnkStruct_0201ed20;

typedef struct {
    u8 pad[0x18];
    s32 f18;
    u8 pad1c[0x38 - 0x1c];
    s32 f38;
} Data_0201ed20;

extern "C" {
extern Data_0201ed20 sProjectileTuning;
extern Fx_0201ed20 **data_027e0068;
extern u8 *gRace;
extern Racer_0201ed20 *gRacers[];
extern void *gAudioManager;
void Projectile_Launch(Fx_0201ed20 *fx, void *owner, s32 type, s32 a3, s32 a4, s32 a5, u8 a6, s32 a7);
void Projectile_InitModel(Fx_0201ed20 *fx);
void AudioManager_PlayEffect3D(void *mgr, u32 id, Vec_0201ed20 *pos);
BOOL Racer_IsCameraTarget(Racer_0201ed20 *r);
void Projectile_HitRacer(UnkStruct_0201ed20 *o, Racer_0201ed20 *r);
void Projectile_Explode(UnkStruct_0201ed20 *o, BOOL flag);
}

#pragma thumb on

static inline void Spawn_0201ed20(void *owner, s32 type)
{
    Fx_0201ed20 *fx;
    s32 i;
    Fx_0201ed20 **tab = data_027e0068;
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

void Projectile_Explode(UnkStruct_0201ed20 *o, BOOL flag)
{
    s32 j;
    Racer_0201ed20 *r;
    s32 dx, dy, dz, d;
    Vec_0201ed20 v;

    if (o->fa8 <= sProjectileTuning.f18) {
        return;
    }
    if (flag) {
        if (o->fa0 == 9) {
            Spawn_0201ed20(o, 0x24);
        } else {
            Spawn_0201ed20(o, 0x23);
        }
        v = o->f4;
        AudioManager_PlayEffect3D(gAudioManager, 0x52f663f9, &v);
    }
    for (j = 0; j < *(s32 *)(gRace + 0x774); j++) {
        r = gRacers[j];
        if (r == o->f50) {
            continue;
        }
        if (!r->f810) {
            continue;
        }
        dx = o->f4.x - r->f4.x;
        dx = ABS_0201ed20(dx);
        dy = o->f4.y - r->f4.y;
        dy = ABS_0201ed20(dy);
        dz = o->f4.z - r->f4.z;
        dz = ABS_0201ed20(dz);
        d = MAX_0201ed20(dx, MAX_0201ed20(dy, dz));
        if (o->fa8 <= d) {
            continue;
        }
        Projectile_HitRacer(o, r);
        if (o->fa8 <= sProjectileTuning.f38) {
            continue;
        }
        if (!flag) {
            continue;
        }
        if (!Racer_IsCameraTarget(r)) {
            continue;
        }
        Spawn_0201ed20(r, 0x23);
    }
}
#pragma thumb reset
