// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Mtx_01ff88d0 Mtx_01ff88d0;

struct Mtx_01ff88d0 {
    fx32 m[9];
};

/* The fx32 * casts in the constructor, operator* and operator+= keep the vectors in memory. */
struct Vec_01ff88d0 {
    fx32 x, y, z;
    Vec_01ff88d0() {}
    Vec_01ff88d0(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_01ff88d0(const Vec_01ff88d0 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Vec_01ff88d0 &operator=(const Vec_01ff88d0 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

#define ROW(mtx, i) (((Vec_01ff88d0 *)(mtx).m)[i])

/* Ray against the track. */
struct Ray_01ff88d0_Vehicle_UpdateWallCollision {
    Vec_01ff88d0 pos;    /* 0x00 */
    Vec_01ff88d0 dir;    /* 0x0c */
    s32 f18;
    fx32 len;            /* 0x1c */
    s32 f20;
    u8 hit;              /* 0x24 */
    Vec_01ff88d0 hitPos; /* 0x28 */
    fx32 dist;           /* 0x34 */
    Vec_01ff88d0 normal; /* 0x38 */
    s32 type;            /* 0x44 */
    u8 pad48[0x78 - 0x48];
};

struct Car_01ff88d0_Vehicle_UpdateWallCollision {
    u8 pad0[0x50];
    Vec_01ff88d0 pos;         /* 0x50 */
    u8 pad5c[0x68 - 0x5c];
    Vec_01ff88d0 tips[4];     /* 0x68 */
    Vec_01ff88d0 roots[4];    /* 0x98 */
    Vec_01ff88d0 lastPos;     /* 0xc8 */
    u8 force;                 /* 0xd4 */
    u8 odd;                   /* 0xd5 */
    Mtx_01ff88d0 rot;         /* 0xd8 */
    u8 padfc[0x12c - 0xfc];
    Vec_01ff88d0 push;        /* 0x12c */
    u8 blocked;               /* 0x138 */
    s32 hits;                 /* 0x13c */
    u8 pad140[0x144 - 0x140];
    s32 count;                /* 0x144 */
    u8 pad148[0x400 - 0x148];
    Ray_01ff88d0_Vehicle_UpdateWallCollision rays[5];     /* 0x400 */
};

extern "C" {
void Vehicle_UpdateWallCollision(Car_01ff88d0_Vehicle_UpdateWallCollision *car, const fx32 &height, const fx32 &length, fx32 &scale, s32 mask);
}

static inline fx32 Mul_01ff88d0(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

static inline Vec_01ff88d0 operator+(const Vec_01ff88d0 &a, const Vec_01ff88d0 &b)
{
    return Vec_01ff88d0(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vec_01ff88d0 operator-(const Vec_01ff88d0 &a, const Vec_01ff88d0 &b)
{
    return Vec_01ff88d0(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vec_01ff88d0 operator-(const Vec_01ff88d0 &a)
{
    return Vec_01ff88d0(-a.x, -a.y, -a.z);
}

static inline Vec_01ff88d0 operator*(const Vec_01ff88d0 &a, fx32 s)
{
    const fx32 *p = (const fx32 *)&a;
    return Vec_01ff88d0(Mul_01ff88d0(p[0], s), Mul_01ff88d0(p[1], s), Mul_01ff88d0(p[2], s));
}

static inline void operator+=(Vec_01ff88d0 &a, const Vec_01ff88d0 &b)
{
    ((fx32 *)&a)[0] = a.x + b.x;
    ((fx32 *)&a)[1] = a.y + b.y;
    ((fx32 *)&a)[2] = a.z + b.z;
}

static inline void operator*=(Vec_01ff88d0 &a, const fx32 &s)
{
    a.x = Mul_01ff88d0(a.x, s);
    a.y = Mul_01ff88d0(a.y, s);
    a.z = Mul_01ff88d0(a.z, s);
}

/* Casts one ray per wheel (two wheels per call, alternating) and moves the car
 * back along rays that hit a type 2 surface. Every fourth call also casts one ray along the
 * path of the car's top.
 * A set bit i in mask lets wheel i skip the direction test. */
void Vehicle_UpdateWallCollision(Car_01ff88d0_Vehicle_UpdateWallCollision *car, const fx32 &height, const fx32 &length, fx32 &scale, s32 mask)
{
    s32 n = 0;
    Vec_01ff88d0 up(ROW(car->rot, 1) * height);
    car->push.x = 0;
    car->push.y = 0;
    car->push.z = 0;
    car->hits = 0;
    Vec_01ff88d0 top(car->pos + up);
    Vec_01ff88d0 fwd(ROW(car->rot, 2) * length * scale);
    Vec_01ff88d0 right(ROW(car->rot, 0) * length);
    int i;
    BOOL active;

    car->odd = !car->odd;
    for (i = 0; i < 4; i++) {
        Vec_01ff88d0 tip;
        switch (i) {
        case 0:
            tip = fwd + right;
            active = !car->odd;
            break;
        case 1:
            tip = -fwd + right;
            active = !car->odd;
            break;
        case 2:
            tip = fwd - right;
            active = car->odd;
            break;
        case 3:
            tip = -fwd - right;
            active = car->odd;
            break;
        }
        if (active) {
            Vec_01ff88d0 root(car->roots[i] + up);
            car->roots[i] = car->pos;
            tip += top;
            car->rays[i].dir = tip - root;
            Vec_01ff88d0 delta(tip - car->tips[i]);
            car->tips[i] = tip;
            if ((mask & (1 << i)) || car->force || VEC_DotProduct((const VecFx32 *)&delta, (const VecFx32 *)&car->rays[i].dir) > 0) {
                car->rays[i].pos = root;
                car->rays[i].len = ((fx32 (*)(const Vec_01ff88d0 *))VEC_Mag)(&car->rays[i].dir);
                car->rays[i].dir *= ((fx32 (*)(fx32))FX_Inv)(car->rays[i].len);
                ((void (*)(void *, Ray_01ff88d0_Vehicle_UpdateWallCollision *, s32))Track_UpdateRay)(gTrack, &car->rays[i], 0);
                if (car->rays[i].hit && car->rays[i].dist < car->rays[i].len && car->rays[i].type == 2) {
                    car->pos += car->rays[i].dir * -(car->rays[i].len - car->rays[i].dist);
                    car->hits |= 1 << i;
                    car->push += car->rays[i].normal;
                    n++;
                }
            }
        }
    }
    car->force = FALSE;
    if (n > 1) {
        VEC_Normalize((const VecFx32 *)&car->push, (VecFx32 *)&car->push);
    }
    if (++car->count != 4) {
        return;
    }
    car->count = 0;
    Vec_01ff88d0 start(car->lastPos + up);
    car->rays[4].pos = start;
    car->rays[4].dir = top - start;
    fx32 len = ((fx32 (*)(const Vec_01ff88d0 *))VEC_Mag)(&car->rays[4].dir);
    car->lastPos = car->pos;
    if (len != 0) {
        car->rays[4].len = len;
        car->rays[4].dir *= ((fx32 (*)(fx32))FX_Inv)(len);
        ((void (*)(void *, Ray_01ff88d0_Vehicle_UpdateWallCollision *, s32))Track_UpdateRay)(gTrack, &car->rays[4], 0);
        if (car->rays[4].hit && car->rays[4].dist < car->rays[4].len + length) {
            car->blocked = TRUE;
            return;
        }
        car->blocked = FALSE;
    } else {
        car->blocked = FALSE;
    }
}
