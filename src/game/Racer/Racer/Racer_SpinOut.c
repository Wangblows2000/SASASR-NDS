#include <nitro/types.h>
#include "w13/rand.h"

typedef struct { fx32 x, y, z; } Vec_0202887c;

typedef struct {
    u8 pad0[0x4 - 0x0];
    Vec_0202887c pos;
    u8 pad10[0x764 - 0x10];
    void *f764;
    u8 pad768[0x814 - 0x768];
    s32 f814;
    u8 pad818[0x85a - 0x818];
    u8 f85a;
    u8 pad85b[0x86c - 0x85b];
    s32 f86c;
    u8 pad870[0x8c0 - 0x870];
    u8 f8c0;
    u8 pad8c1[0x8c4 - 0x8c1];
    fx32 f8c4;
    u8 pad8c8[0x908 - 0x8c8];
    s32 f908;
    u8 pad90c[0x928 - 0x90c];
    s32 f928;
    u8 pad92c[0x930 - 0x92c];
    s32 f930;
    u8 pad934[0xa60 - 0x934];
    Vec_0202887c fa60;
    u8 pada6c[0xa80 - 0xa6c];
    UnkRand_w13 rng;
} Obj_0202887c;

typedef struct { u8 pad0[0x24]; Obj_0202887c *f24; } Cam_0202887c;

typedef struct {
    u8 pad0[0x48];
    Cam_0202887c *f48;
    u8 pad4c[0x77c - 0x4c];
    s32 f77c;
} G_0202887c;

extern G_0202887c *gRace;
extern void *gAudioManager;

void RacerAnimator_PlaySpinLeft(void *p);
void RacerAnimator_PlaySpinRight(void *p);
void AudioManager_PlayEffect3D(void *a, u32 id, Vec_0202887c *v);
void VEC_Normalize(Vec_0202887c *a, Vec_0202887c *b);
fx32 FX_Mul(fx32 a, fx32 b);
void Racer_SetDriveState(Obj_0202887c *o, s32 a);
void Rumble_PlayLightHit(void);

#pragma thumb on

static inline fx32 FX_Mul_0202887c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

void Racer_SpinOut(Obj_0202887c *o, fx32 *p)
{
    Vec_0202887c v;
    fx32 s;
    BOOL f;

    if (o->f908 != 0)
        return;
    o->f85a = 0;
    o->f8c0 = 0;
    if (Rand32_w13(&o->rng, 2))
        RacerAnimator_PlaySpinLeft(o->f764);
    else
        RacerAnimator_PlaySpinRight(o->f764);
    v.x = o->pos.x;
    v.y = o->pos.y;
    v.z = o->pos.z;
    AudioManager_PlayEffect3D(gAudioManager, 0xb7a447eb, &v);
    if (o->fa60.x != 0 || o->fa60.y != 0 || o->fa60.z != 0)
        VEC_Normalize(&o->fa60, &o->fa60);
    s = FX_Mul(o->f8c4, *p);
    o->fa60.x = FX_Mul_0202887c(o->fa60.x, s);
    o->fa60.y = FX_Mul_0202887c(o->fa60.y, s);
    o->fa60.z = FX_Mul_0202887c(o->fa60.z, s);
    o->f908 = 30;
    f = TRUE;
    if (o->f814 != 2 && o->f814 != 1)
        f = FALSE;
    if (f)
        Racer_SetDriveState(o, 0);
    o->f86c = 0;
    if (o->f930 == 0) {
        if (gRace->f77c == 2) {
            o->f928 += 1000;
            if (o->f928 > 10000)
                o->f928 = 10000;
            if (o->f928 < 0)
                o->f928 = 0;
        }
        o->f930 = 60;
    }
    if (gRace->f48->f24 == o)
        Rumble_PlayLightHit();
}

#pragma thumb reset
