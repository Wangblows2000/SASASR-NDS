#include <nitro/types.h>
#pragma thumb on
#define ABS_0202cfb0(a) ((a) < 0 ? -(a) : (a))
#define MAX_0202cfb0(a, b) ((a) >= (b) ? (a) : (b))
typedef struct { s32 x, y, z; } Vec_0202cfb0;
typedef struct UnkObj_0202cfb0 UnkObj_0202cfb0;
typedef struct {
    s32 val;
    s32 dist;
    UnkObj_0202cfb0 *who;
} UnkRes_0202cfb0;
struct UnkObj_0202cfb0 {
    u8 pad0[4];
    Vec_0202cfb0 pos;
    u8 pad10[0x668 - 0x10];
    u32 f668;
    s32 f66c;
    s32 f670;
    u8 *f674;
    u8 pad678[4];
    u8 f67c[0x690 - 0x67c];
    UnkRes_0202cfb0 r690;
    u8 pad69c[0x838 - 0x69c];
    s32 f838;
};
typedef struct { u8 pad[0x774]; s32 n; } UnkG6c_0202cfb0;
typedef struct { u8 pad[0x3c]; s32 f3c; s32 f40; } UnkStruct_02105dd0;
extern UnkG6c_0202cfb0 *gRace;
extern UnkObj_0202cfb0 *gRacers[];
extern UnkStruct_02105dd0 data_02105dd0;
BOOL Racer_UpdateSoundSource(UnkObj_0202cfb0 *, void *, UnkRes_0202cfb0 *);
void STAudio_Stop(u32);
void STAudio_SetVolume(u32, u16);
void STAudio_SetFreqOffset(u32, s32 *);
void STAudio_Play(u32, s32, s32);
s32 FX_Div(s32, s32);
s32 FX_Mul(s32, s32);

static inline s32 Dist_0202cfb0(s32 x, s32 y, s32 z, s32 bx, s32 by, s32 bz) {
    s32 dx = ABS_0202cfb0(x - bx);
    s32 dy = ABS_0202cfb0(y - by);
    s32 dz = ABS_0202cfb0(z - bz);
    return MAX_0202cfb0(dx, MAX_0202cfb0(dy, dz));
}

static inline void CopyRes_0202cfb0(UnkRes_0202cfb0 *d, const UnkRes_0202cfb0 *s) {
    d->val = s->val;
    d->dist = s->dist;
    d->who = s->who;
}

static inline void SetPitch_0202cfb0(u32 id, s32 p) {
    s32 a = p;
    STAudio_SetFreqOffset(id, &a);
}

void Racer_UpdateOpponentSound(UnkObj_0202cfb0 *o) {
    UnkRes_0202cfb0 best;
    s32 r2[3];
    s32 i;
    BOOL found;
    s32 x;
    s32 y;
    s32 z;
    best.who = 0;
    best.dist = 0x7fffffff;
    x = o->pos.x;
    y = o->pos.y;
    z = o->pos.z;
    for (i = 0; i < gRace->n; i++) {
        UnkObj_0202cfb0 *e = gRacers[i];
        if (e != o) {
            s32 bx = e->pos.x;
            s32 by = e->pos.y;
            s32 bz = e->pos.z;
            s32 d = Dist_0202cfb0(x, y, z, bx, by, bz);
            if (d < best.dist) {
                best.who = e;
                best.val = e->f838;
                best.dist = d;
            }
        }
    }
    found = FALSE;
    if (Racer_UpdateSoundSource(o, &o->f668, &best)) {
        STAudio_Stop(0xbca8dfba);
        STAudio_Stop(0xdb9f0605);
        STAudio_Stop(0x0ed22f21);
        found = TRUE;
    }
    if (o->f674 != 0) {
        u8 *q = o->f674;
        u32 vol = 5000 - o->f668;
        u32 t = o->f670 >> 12;
        s32 v;
        s32 pitch;
        if (t > 200) {
            vol += (t - 200) * 5000 / 1800;
            if (vol > 5000) vol = 5000;
        }
        v = *(s32 *)(q + 0x8c4);
        vol += 100;
        pitch = FX_Mul(FX_Div(v - 0x3000, 0x11000), data_02105dd0.f40) + 0x1000;
        if (pitch > data_02105dd0.f3c) pitch = 0x1333;
        if (v < 0x3000) vol = 10000;
        STAudio_SetVolume(0xbca8dfba, vol);
        SetPitch_0202cfb0(0xbca8dfba, pitch);
        STAudio_SetVolume(0xdb9f0605, vol);
        SetPitch_0202cfb0(0xdb9f0605, pitch);
        STAudio_SetVolume(0x0ed22f21, vol);
        SetPitch_0202cfb0(0x0ed22f21, pitch);
        if (found == TRUE) {
            switch (o->f66c) {
            case 2:
                STAudio_Play(0xbca8dfba, 0, 0);
                break;
            case 1:
                STAudio_Play(0xdb9f0605, 0, 0);
                break;
            case 3:
                STAudio_Play(0x0ed22f21, 0, 0);
                break;
            }
        }
    }
    Racer_UpdateSoundSource(o, o->f67c, &o->r690);
    r2[1] = 0x7d0000;
    r2[2] = 0;
    CopyRes_0202cfb0(&o->r690, (UnkRes_0202cfb0 *)r2);
}
#pragma thumb reset
