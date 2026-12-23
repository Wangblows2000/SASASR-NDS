// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { s32 x, y, z; } Vec_02035a50;

struct Fx_02035a50 {
    s32 v;
    Fx_02035a50(s32 a) : v(a) {}
};
static inline Fx_02035a50 operator-(const Fx_02035a50 &a) { return Fx_02035a50(-a.v); }
static inline Fx_02035a50 operator-(const Fx_02035a50 &a, const Fx_02035a50 &b) { return Fx_02035a50(a.v - b.v); }
static inline Fx_02035a50 &operator+=(Fx_02035a50 &a, const Fx_02035a50 &b) { a.v += b.v; return a; }
static inline bool operator<(const Fx_02035a50 &a, const Fx_02035a50 &b) { return a.v < b.v; }
static inline bool operator<=(const Fx_02035a50 &a, const Fx_02035a50 &b) { return a.v <= b.v; }

typedef struct { u8 pad0[0x10]; void *f10; } Sub40_02035a50;

struct Hdr_02035a50 { u32 f0; };
struct Racer_02035a50 : Hdr_02035a50 {
    Vec_02035a50 pos;
};

typedef struct {
    u8 pad0[4];
    Vec_02035a50 pos;
    u8 pad10[0x40 - 0x10];
    Sub40_02035a50 *f40;
    u8 pad44[0x50 - 0x44];
    Vec_02035a50 f50;
    u8 pad5c[0x74 - 0x5c];
    u8 b74;
    u8 pad75[3];
    Vec_02035a50 f78;
    u8 pad84[0xfc - 0x84];
    Vec_02035a50 dir;
    s32 f108;
    s32 f10c;
    Fx_02035a50 f110;
    Fx_02035a50 f114;
    Fx_02035a50 f118;
    u8 b11c;
    u8 pad11d[3];
    s32 f120;
    u8 pad124[4];
    s32 f128;
    u8 pad12c[0x13c - 0x12c];
    s32 f13c;
    u8 pad140[4];
    s32 f144;
} Obj_02035a50;

typedef struct { u32 id; u8 pad[0x18]; } Snd_02035a50;
typedef struct { u8 pad[0x20]; Fx_02035a50 f20; } K_02035a50;

extern "C" {
extern void *gTrack;
extern void *gAudioManager;
extern Snd_02035a50 data_020ec51c[];
extern Snd_02035a50 data_020ec520[];
extern Snd_02035a50 data_020ec524[];
extern K_02035a50 kTrapHashMonkeyBall;
extern Fx_02035a50 data_021071ac;
extern u8 *gRace;
extern Racer_02035a50 *gRacers[];
extern void *data_027e0068;
void Track_UpdateRay(void *, Vec_02035a50 *, u8);
void Trap_ChooseEnemyDirection(Obj_02035a50 *);
void AudioManager_PlayEffect2D(void *, u32);
void AudioManager_PlayEffect3D(void *, u32, Vec_02035a50 *);
void AnimPlayer_Play(void *, s32, s32, s32, s32, s32);
void AnimPlayer_SetDefault(void *, s32, s32, s32);
s64 FX_CosFx64c(s32);
s64 FX_SinFx64c(s32);
void MTX_RotY33_(void *, s32, s32);
void VEC_Normalize(Vec_02035a50 *, Vec_02035a50 *);
s32 FX_Atan2(s32, s32);
void ProjectilePool_Fire(void *, Obj_02035a50 *, s32, s32, Racer_02035a50 *, u8, u32);
void Trap_UpdateEnemy(Obj_02035a50 *o);
}

#define ABSZ_(a, z) ((a) < (z) ? -(a) : (a))
#define ABS_02035a50(a) ((a) < 0 ? -(a) : (a))
#define MAX_02035a50(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 FxMul_02035a50(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void PlaySnd_02035a50(u32 key, Racer_02035a50 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, key);
    } else {
        Vec_02035a50 v;
        const Vec_02035a50 *pp = &src->pos;
        v.x = pp->x;
        v.y = pp->y;
        v.z = pp->z;
        AudioManager_PlayEffect3D(gAudioManager, key, &v);
    }
}

static inline void Scale_02035a50(s32 *o, const Vec_02035a50 *a, fx32 k)
{
    fx32 rz = FxMul_02035a50(a->z, k);
    fx32 ry = FxMul_02035a50(a->y, k);
    fx32 rx = FxMul_02035a50(a->x, k);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void VAdd_02035a50(s32 *o, const Vec_02035a50 *a, const Vec_02035a50 *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void VSub_02035a50(s32 *o, const Vec_02035a50 *a, const Vec_02035a50 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline s32 Dist_02035a50(const Vec_02035a50 *a, const Vec_02035a50 *b)
{
    s32 dx = ABS_02035a50(a->x - b->x);
    s32 dy = ABS_02035a50(a->y - b->y);
    s32 dz = ABS_02035a50(a->z - b->z);
    return MAX_02035a50(dx, MAX_02035a50(dy, dz));
}

#pragma thumb on

void Trap_UpdateEnemy(Obj_02035a50 *o)
{
    Vec_02035a50 w;
    Vec_02035a50 d;
    Vec_02035a50 v;
    s32 best;
    s32 i;
    s32 n;
    s32 bestd;
    s32 diff;
    s32 cs, sn;

    if (o->f120 == 0) {
        return;
    }
    if (o->f120 == 2) {
        Scale_02035a50((s32 *)&v, &o->dir, o->f108);
        VAdd_02035a50((s32 *)&w, &o->pos, &v);
        w.y += 0x14000;
        o->f50.x = w.x;
        o->f50.y = w.y;
        o->f50.z = w.z;
        Track_UpdateRay(gTrack, &o->f50, o->b11c);
        o->b11c = 0;
        if (o->b74 && ABS_02035a50(o->pos.y - o->f78.y) < 0xa000) {
            o->pos.x = o->f78.x;
            o->pos.y = o->f78.y;
            o->pos.z = o->f78.z;
        } else {
            Trap_ChooseEnemyDirection(o);
            o->b11c = 1;
        }
        if (--o->f10c == 0) {
            Trap_ChooseEnemyDirection(o);
            PlaySnd_02035a50(data_020ec524[o->f13c].id, 0);
        }
    } else if (o->f120 == 1) {
        o->f110 += o->f118;
        if (ABSZ_(o->f114 - o->f110, data_021071ac) <= ABSZ_(o->f118, kTrapHashMonkeyBall.f20)) {
            o->f120 = 2;
            o->f110 = o->f114;
            AnimPlayer_Play(o->f40->f10, o->f144, 0, 0x1000, 4, 0);
            AnimPlayer_SetDefault(o->f40->f10, o->f144, 0x1000, 0);
            PlaySnd_02035a50(data_020ec520[o->f13c].id, 0);
        }
        cs = (s32)(FX_CosFx64c(o->f110.v) >> 20);
        sn = (s32)(FX_SinFx64c(o->f110.v) >> 20);
        MTX_RotY33_(&o->pad0[0x10], sn, cs);
    } else if (o->f120 == 3) {
        best = -1;
        bestd = 0x7fffffff;
        for (i = 0, n = *(s32 *)(gRace + 0x774); i < n; i++) {
            s32 m = Dist_02035a50(&o->pos, &gRacers[i]->pos);
            if (m < bestd) {
                best = i;
                bestd = m;
            }
        }
        VSub_02035a50((s32 *)&d, &gRacers[best]->pos, &o->pos);
        VEC_Normalize(&d, &d);
        diff = FX_Atan2(d.x, d.z) - o->f110.v;
        if (diff > 0x3244) {
            diff -= 0x6488;
        } else if (diff < -0x3244) {
            diff += 0x6488;
        }
        if (diff > 0) {
            o->f110.v += 0x29;
        } else if (diff < 0) {
            o->f110.v -= 0x29;
        }
        cs = (s32)(FX_CosFx64c(o->f110.v) >> 20);
        sn = (s32)(FX_SinFx64c(o->f110.v) >> 20);
        MTX_RotY33_(&o->pad0[0x10], sn, cs);
        if (o->f128 == 0) {
            if (ABS_02035a50(diff) < 0xcd && bestd < 0x1f4000) {
                PlaySnd_02035a50(data_020ec51c[o->f13c].id, gRacers[best]);
                ProjectilePool_Fire(data_027e0068, o, 5, 0, gRacers[best], 0, 0);
                o->f128 = 300;
                if (o->f144 != 0) {
                    AnimPlayer_Play(o->f40->f10, o->f144, 0, 0x1000, 0, 0);
                }
            }
        } else {
            o->f128--;
        }
    }
}

#pragma thumb reset
