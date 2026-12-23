// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

struct Vec_02029364;
static inline void Scale_02029364(s32 *out, const Vec_02029364 *v, fx32 s);
struct Vec_02029364 {
    fx32 x, y, z;
    void Scale(s32 *out, fx32 s) const { Scale_02029364(out, this, s); }
};
struct Mtx_02029364 {
    Vec_02029364 r[3];
    const Vec_02029364 &Row(s32 i) const { return r[i]; }
};

typedef struct {
    u8 pad0[0x10 - 0x0];
    Mtx_02029364 mtx;
    u8 pad34[0x6a8 - 0x34];
    fx32 f6a8;
    u8 pad6ac[0x764 - 0x6ac];
    void *f764;
    u8 pad768[0x814 - 0x768];
    s32 state;
    s32 f818;
    u8 pad81c[0x85a - 0x81c];
    u8 f85a;
    u8 pad85b[0x8c0 - 0x85b];
    u8 f8c0;
    u8 pad8c1[0x8cc - 0x8c1];
    s32 f8cc;
    u8 pad8d0[0x8e8 - 0x8d0];
    s32 f8e8;
    u8 pad8ec[0x8f0 - 0x8ec];
    s32 f8f0;
    u8 pad8f4[0x908 - 0x8f4];
    s32 f908;
    u8 pad90c[0x91c - 0x90c];
    s32 f91c;
    s32 f920;
    s32 f924;
    u8 pad928[0x92c - 0x928];
    u8 f92c;
    u8 pad92d[0x978 - 0x92d];
    s32 f978;
    u8 pad97c[0x988 - 0x97c];
    s32 f988;
    Mtx_02029364 f98c;
    u8 pad9b0[0xa60 - 0x9b0];
    Vec_02029364 fa60;
} Obj_02029364;

typedef struct { u8 pad0[0x24]; Obj_02029364 *f24; } Cam_02029364;
typedef struct { u8 pad0[0x48]; Cam_02029364 *f48; } G_02029364;
typedef struct { u8 pad0[0x14]; s32 f14; } Cfg_02029364;
typedef struct { u8 pad0[0x24]; fx32 f24; } Prm_02029364;

extern "C" {
extern G_02029364 *gRace;
extern Cfg_02029364 sRacerShared;
extern Prm_02029364 data_02105d50;

void VEC_Normalize(Vec_02029364 *a, Vec_02029364 *b);
void Rumble_PlayHeavyHit(void);
void Rumble_PlayBoost(void);
void RacerAnimator_PlayBoost(void *p);
void Racer_SetDriveState(Obj_02029364 *o, s32 state);
}

#pragma thumb on

static inline fx32 FX_Mul_02029364(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Scale_02029364(s32 *out, const Vec_02029364 *v, fx32 s)
{
    fx32 z = FX_Mul_02029364(v->z, s);
    fx32 y = FX_Mul_02029364(v->y, s);
    fx32 x = FX_Mul_02029364(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

void Racer_SetDriveState(Obj_02029364 *o, s32 state)
{
    s32 cur = o->state;

    if (state == cur || (cur == 4 && state != 0))
        return;
    if (cur == 4 && state == 0) {
        fx32 s = o->f6a8;
        VEC_Normalize(&o->fa60, &o->fa60);
        o->fa60.x = FX_Mul_02029364(o->fa60.x, s);
        o->fa60.y = FX_Mul_02029364(o->fa60.y, s);
        o->fa60.z = FX_Mul_02029364(o->fa60.z, s);
    }
    if (o->state == 2 && o->f818 == 2)
        o->f818 = 3;
    if (state != 2 && state != 1 && o->f818 == 2)
        o->f818 = 3;
    if (state == 3) {
        if (gRace->f48->f24 == o)
            Rumble_PlayHeavyHit();
        o->f85a = 0;
        o->f8c0 = 0;
        o->f8cc = 0;
        o->f988 = 90;
        o->f908 = 90;
        o->f98c = o->mtx;
        if (sRacerShared.f14 != 0 && o->f91c < 0)
            o->f91c = 0;
    } else if (state == 1) {
        Vec_02029364 v;
        RacerAnimator_PlayBoost(o->f764);
        if (gRace->f48->f24 == o)
            Rumble_PlayBoost();
        o->f818 = 1;
        o->f92c = 1;
        o->f8e8 = -31;
        o->f8f0 = 0;
        o->mtx.Row(2).Scale((s32 *)&v, data_02105d50.f24);
        o->fa60.x += v.x;
        o->fa60.y += v.y;
        o->fa60.z += v.z;
        o->f920 = 30;
        o->f924 = 40;
    } else if (state == 4) {
        o->f924 = 300;
        o->f978 = 300;
    }
    o->state = state;
}

#pragma thumb reset
