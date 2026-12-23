#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02028a4c;

typedef struct {
    u8 pad0[0x28];
    fx32 f28;
} UnkStruct_02105d50_02028a4c;

typedef struct {
    u8 pad0[0x24];
    void *f24;
} UnkStruct_02028a4c_obj;

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fc;
    u8 pad10[0x764 - 0x10];
    s32 f764;
    u8 pad768[0x7b4 - 0x768];
    u8 f7b4[0x85a - 0x7b4];
    u8 f85a;
    u8 pad85b[0x8c0 - 0x85b];
    u8 f8c0;
    u8 pad8c1[0x928 - 0x8c1];
    s32 f928;
    u8 pad92c[0x930 - 0x92c];
    s32 f930;
    u8 pad934[0xa60 - 0x934];
    fx32 fa60[3];
} UnkStruct_02028a4c;

extern UnkStruct_02105d50_02028a4c data_02105d50;
extern void *gAudioManager;
extern u8 *gRace;

void Racer_SetDriveState(UnkStruct_02028a4c *self, s32 a);
void RacerCounters_Add(void *p, s32 a, s32 b);
void RacerAnimator_PlayFlipOut(s32 a);
void AudioManager_PlayEffect3D(void *p, u32 key, Vec_02028a4c *v);
void Rumble_PlayHeavyHit(void);

#pragma thumb on
/* _ull_mul: signed operands widened, then multiplied as u64 */
static inline fx32 FX_Mul_02028a4c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

void Racer_FlipOut(UnkStruct_02028a4c *self)
{
    Vec_02028a4c v;

    Racer_SetDriveState(self, 3);
    RacerCounters_Add(self->f7b4, 4, 1);
    self->f85a = 0;
    self->f8c0 = 0;
    RacerAnimator_PlayFlipOut(self->f764);
    v.x = self->f4;
    v.y = self->f8;
    v.z = self->fc;
    AudioManager_PlayEffect3D(gAudioManager, 0x37a1f99a, &v);
    if (self->f930 == 0) {
        if (*(s32 *)(gRace + 0x77c) == 2) {
            self->f928 += 1000;
            if (self->f928 > 10000)
                self->f928 = 10000;
            if (self->f928 < 0)
                self->f928 = 0;
        }
        self->f930 = 0x3c;
    }
    if ((*(UnkStruct_02028a4c_obj **)(gRace + 0x48))->f24 == self)
        Rumble_PlayHeavyHit();
    self->fa60[0] = FX_Mul_02028a4c(self->fa60[0], data_02105d50.f28);
    self->fa60[1] = FX_Mul_02028a4c(self->fa60[1], data_02105d50.f28);
    self->fa60[2] = FX_Mul_02028a4c(self->fa60[2], data_02105d50.f28);
}
#pragma thumb reset
