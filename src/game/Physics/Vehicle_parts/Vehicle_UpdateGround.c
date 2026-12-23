// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x01ffff20-0x01ffff24
// The TU's .text starts at 0x01ff8114, not at the function: the static `lookAhead` (4 bytes, zero in the
// ROM, set at run time under the guard at 0x01ffff20) is in the code section, ahead of the function.
#include <nitro/types.h>
#include "game/Physics/Vehicle.h"
#include "engine/Math/Math.h"
#include "game/Racer/Racer.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Mtx_01ff8118 Mtx_01ff8118;
typedef struct Ray_01ffe3c0_Track_UpdateRay Ray_01ffe3c0_Track_UpdateRay;

struct Mtx_01ff8118 {
    fx32 m[9];
};

struct Vec_01ff8118 {
    fx32 x, y, z;
    Vec_01ff8118() {}
    Vec_01ff8118(fx32 ax, fx32 ay, fx32 az)
    {
        ((fx32 *)this)[0] = ax;
        ((fx32 *)this)[1] = ay;
        ((fx32 *)this)[2] = az;
    }
    Vec_01ff8118(const Vec_01ff8118 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Vec_01ff8118 &operator=(const Vec_01ff8118 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

#define ROW(mtx, i) (((Vec_01ff8118 *)(mtx).m)[i])

/* Ray against the track; from hitPos on it is the result. */
struct Ray_01ff8118_Vehicle_UpdateGround {
    Vec_01ff8118 pos;    /* 0x00 */
    Vec_01ff8118 dir;    /* 0x0c */
    s32 f18;
    fx32 back;           /* 0x1c */
    s32 f20;
    u8 hit;              /* 0x24 */
    Vec_01ff8118 hitPos; /* 0x28 */
    fx32 dist;           /* 0x34 */
    Vec_01ff8118 normal; /* 0x38 */
    u8 pad44[0x78 - 0x44];
};

struct Fx_01ff8118 {
    fx32 v;
    Fx_01ff8118(fx32 a) : v(a) {}
    operator const fx32 &() const { return v; }
};

struct Car_01ff8118_Vehicle_UpdateGround {
    u8 pad0[0x50];
    Vec_01ff8118 pos;        /* 0x50 */
    Vec_01ff8118 prevPos;    /* 0x5c */
    u8 pad68[0xd8 - 0x68];
    Mtx_01ff8118 rot;        /* 0xd8 */
    Mtx_01ff8118 ground;     /* 0xfc */
    u8 onGround;             /* 0x120 */
    u8 landed;               /* 0x121 */
    s32 airTime;             /* 0x124 */
    s32 groundTime;          /* 0x128 */
    u8 pad12c[0x144 - 0x12c];
    s32 wheel;               /* 0x144 */
    Vec_01ff8118 normals[4]; /* 0x148 */
    Vec_01ff8118 offsets[4]; /* 0x178 */
    Ray_01ff8118_Vehicle_UpdateGround ray;        /* 0x1a8 */
    Ray_01ff8118_Vehicle_UpdateGround wheels[4];  /* 0x220 */
};

extern "C" {
void Vehicle_UpdateGround(Car_01ff8118_Vehicle_UpdateGround *car, const Vec_01ff8118 &vel, const Mtx_01ff8118 &turn, const fx32 &height,
                   const fx32 &margin, u8 align, u8 upright, u8 near);
}

static inline fx32 Mul_01ff8118(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

static inline void Set_01ff8118(fx32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline Vec_01ff8118 operator+(const Vec_01ff8118 &a, const Vec_01ff8118 &b)
{
    return Vec_01ff8118(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vec_01ff8118 operator*(const Vec_01ff8118 &a, const fx32 &s)
{
    return Vec_01ff8118(Mul_01ff8118(a.x, s), Mul_01ff8118(a.y, s), Mul_01ff8118(a.z, s));
}

static inline void AddTo_01ff8118(Vec_01ff8118 &a, const Vec_01ff8118 &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

static inline Vec_01ff8118 Normalized_01ff8118(const Vec_01ff8118 &v)
{
    Vec_01ff8118 t(v);
    VEC_Normalize((const VecFx32 *)&t, (VecFx32 *)&t);
    return t;
}

static inline void Ortho_01ff8118(Mtx_01ff8118 &m)
{
    Vec_01ff8118 up;
    Vec_01ff8118 fwd;
    up = Normalized_01ff8118(ROW(m, 1));
    fwd = Normalized_01ff8118(ROW(m, 2));
    VEC_CrossProduct((const VecFx32 *)&up, (const VecFx32 *)&fwd, (VecFx32 *)&ROW(m, 0));
    VEC_Normalize((const VecFx32 *)&ROW(m, 0), (VecFx32 *)&ROW(m, 0));
    VEC_CrossProduct((const VecFx32 *)&ROW(m, 0), (const VecFx32 *)&up, (VecFx32 *)&ROW(m, 2));
    VEC_Normalize((const VecFx32 *)&ROW(m, 2), (VecFx32 *)&ROW(m, 2));
    ROW(m, 1) = up;
}

/* NitroSDK style ITCM section: const data goes next to the code. */
#pragma define_section ITCM ".text" ".bss" abs32 RWX
#pragma section ITCM begin
/*
 * Moves and turns the car, then puts it on the track. One ray goes down from the car's centre and one per frame
 * from the next wheel; the mean of the last four wheel normals gives the ground orientation.
 */
void Vehicle_UpdateGround(Car_01ff8118_Vehicle_UpdateGround *car, const Vec_01ff8118 &vel, const Mtx_01ff8118 &turn, const fx32 &height,
                   const fx32 &margin, u8 align, u8 upright, u8 near)
{
    car->prevPos = car->pos;
    car->airTime++;
    car->landed = FALSE;
    AddTo_01ff8118(car->pos, vel);
    Mtx33_Mul((const Mtx33_01ffeb98 *)&car->rot, (const Mtx33_01ffeb98 *)&turn, (Mtx33_01ffeb98 *)&car->rot);

    Vec_01ff8118 fwd(ROW(car->rot, 2));
    Vec_01ff8118 start;
    Vec_01ff8118 off;
    if (align) {
        off = ROW(car->rot, 1) * height;
        car->ray.back = 0x14000;
    } else {
        car->ray.back = 0;
        off = Vec_01ff8118(0, height, 0);
    }
    Set_01ff8118((fx32 *)&start, car->pos.x + off.x, car->pos.y + off.y, car->pos.z + off.z);
    car->ray.pos = start;
    car->ray.dir = Vec_01ff8118(0, -0x1000, 0);
    if (align) {
        MTX_MultVec33((const VecFx32 *)&car->ray.dir, (const fx32 *)&car->rot, (VecFx32 *)&car->ray.dir);
    }
    Track_UpdateRay((World_01ffe3c0 *)gTrack, (Ray_01ffe3c0_Track_UpdateRay *)&car->ray, 0);
    if (car->ray.hit) {
        Vec_01ff8118 n(car->ray.normal);
        int i = car->wheel;
        static const Fx_01ff8118 lookAhead(0x6000);
        Vec_01ff8118 w;
        Vec_01ff8118 right;
        MTX_MultVec33((const VecFx32 *)&car->offsets[i], (const fx32 *)&car->rot, (VecFx32 *)&w);
        AddTo_01ff8118(w, vel * lookAhead);
        car->wheels[i].back = car->ray.back;
        car->wheels[i].pos = car->ray.pos + w;
        car->wheels[i].dir = car->ray.dir;
        Track_UpdateRay((World_01ffe3c0 *)gTrack, (Ray_01ffe3c0_Track_UpdateRay *)&car->wheels[i], 0);
        if (car->wheels[i].hit && car->wheels[i].dist < 0x46000) {
            car->normals[i] = *(const Vec_01ff8118 *)&car->wheels[i].normal;
        } else {
            car->normals[i] = car->ray.normal;
        }
        if ((align && car->ray.dist < (near ? 0x64000 : 0x3e8000)) || margin + height > car->ray.dist) {
            if (!car->onGround) {
                car->landed = TRUE;
            }
            car->onGround = TRUE;
        } else {
            if (car->onGround) {
                car->airTime = 1;
            }
            car->onGround = FALSE;
        }
        if (car->landed) {
            for (s32 j = 0; j < 4; j++) {
                car->normals[j] = car->ray.normal;
            }
        }
        n = (car->normals[0] + car->normals[1] + car->normals[2] + car->normals[3]) * kWheelNormalWeight;
        VEC_CrossProduct((const VecFx32 *)&n, (const VecFx32 *)&fwd, (VecFx32 *)&right);
        VEC_Normalize((const VecFx32 *)&right, (VecFx32 *)&right);
        VEC_CrossProduct((const VecFx32 *)&right, (const VecFx32 *)&n, (VecFx32 *)&fwd);
        VEC_Normalize((const VecFx32 *)&fwd, (VecFx32 *)&fwd);
        ROW(car->ground, 0) = right;
        ROW(car->ground, 1) = n;
        ROW(car->ground, 2) = fwd;
        if (car->onGround) {
            car->pos = car->ray.hitPos;
            car->rot = car->ground;
        } else {
            Ortho_01ff8118(car->rot);
        }
    } else {
        if (car->onGround) {
            car->airTime = 1;
        }
        if (upright) {
            ROW(car->rot, 1) = Vec_01ff8118(0, 0x1000, 0);
        }
        Ortho_01ff8118(car->rot);
        car->onGround = FALSE;
    }
    if (car->onGround) {
        car->groundTime++;
    } else {
        car->groundTime = 0;
    }
}

#pragma section ITCM end
