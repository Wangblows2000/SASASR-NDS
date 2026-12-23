// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0200ea3c {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Model_0200ea3c {
    u8 pad0[4];
    u8 f4;
};

struct Obj_0200ea3c {
    u8 pad0[4];
    Vec_0200ea3c pos;
    u8 pad10[0x40 - 0x10];
    Model_0200ea3c *f40;
    u8 pad44[0xc];
    u32 f50;
    u16 f54;
    u8 pad56[2];
    Vec_0200ea3c base;
    Vec_0200ea3c amp;
};

struct Racer_0200ea3c {
    u8 pad0[4];
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Mgr_0200ea3c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void Hit(Racer_0200ea3c *r, Obj_0200ea3c *o);
};

struct G_0200ea3c {
    u8 pad0[0x60];
    Mgr_0200ea3c *f60;
    u8 pad64[0x774 - 0x64];
    s32 n;
};

extern "C" {

extern s16 FX_SinCosTable_[];
extern G_0200ea3c *gRace;
extern Racer_0200ea3c *gRacers[];
extern void *gAudioManager;

void AudioManager_PlayEffect2D(void *, u32);
void RacerCounters_Add(void *, s32, s32);
void Collectible_Update(Obj_0200ea3c *o);

}

#define ABS_0200ea3c(x) ((x) < 0 ? -(x) : (x))
#define MAX_0200ea3c(a, b) ((a) >= (b) ? (a) : (b))

static inline fx32 Mul_0200ea3c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void VecSet_0200ea3c(Vec_0200ea3c *v, fx32 x, fx32 y, fx32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void VecAdd_0200ea3c(const Vec_0200ea3c *a, const Vec_0200ea3c *b, Vec_0200ea3c *out)
{
    VecSet_0200ea3c(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

#pragma thumb on

void Collectible_Update(Obj_0200ea3c *o)
{
    Vec_0200ea3c p;
    Vec_0200ea3c sc;
    fx32 s;
    s32 i;
    s32 n;
    Racer_0200ea3c *r;
    fx32 dx;
    fx32 dy;
    fx32 dz;

    if (!o->f40->f4) {
        return;
    }
    o->f54 += 1000;
    s = FX_SinCosTable_[(o->f54 >> 4) * 2] + 0x800;
    VecSet_0200ea3c((Vec_0200ea3c *)&sc, Mul_0200ea3c(o->amp.x, s), Mul_0200ea3c(o->amp.y, s), Mul_0200ea3c(o->amp.z, s));
    VecAdd_0200ea3c(&o->base, (Vec_0200ea3c *)&sc, (Vec_0200ea3c *)&p);
    o->pos = p;
    n = gRace->n;
    for (i = 0; i < n; i++) {
        r = gRacers[i];
        if (*((u8 *)r + 0xacc) == 0) {
            dx = o->base.x - r->x;
            dx = ABS_0200ea3c(dx);
            dy = o->base.y - r->y;
            dy = ABS_0200ea3c(dy);
            dz = o->base.z - r->z;
            dz = ABS_0200ea3c(dz);
            if (MAX_0200ea3c(dx, MAX_0200ea3c(dy, dz)) < 0x1e000) {
                AudioManager_PlayEffect2D(gAudioManager, o->f50);
                RacerCounters_Add((u8 *)r + 0x7b4, 8, 1);
                gRace->f60->Hit(r, o);
                o->f40->f4 = 0;
                return;
            }
        }
    }
}

#pragma thumb reset
