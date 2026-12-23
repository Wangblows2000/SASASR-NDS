// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Cfg_02027394 Cfg_02027394;

struct Cfg_02027394 { u8 pad0[0x44]; fx32 f44; };

static inline fx32 FX_Mul_02027394(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02027394 {
    fx32 x, y, z;
    Vec_02027394() {}
    Vec_02027394(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_02027394(const Vec_02027394 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02027394 &operator=(const Vec_02027394 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    Vec_02027394 operator*(fx32 s) const
    {
        return Vec_02027394(FX_Mul_02027394(x, s), FX_Mul_02027394(y, s), FX_Mul_02027394(z, s));
    }
    Vec_02027394 operator+(const Vec_02027394 &o) const
    {
        return Vec_02027394(x + o.x, y + o.y, z + o.z);
    }
};

typedef struct {
    u8 pad0[0x4c];
    u16 f4c;
    u16 f4e;
    Vec_02027394 f50;
} Light_02027394_Racer_UpdateLighting;

struct Obj_02027394_Racer_UpdateLighting {
    u8 pad0[0x40];
    Light_02027394_Racer_UpdateLighting *f40;
    u8 pad44[0x1cc - 0x44];
    u8 f1cc;
    u8 pad1cd[0x1f4 - 0x1cd];
    u16 f1f4;
    u8 pad1f6[0x804 - 0x1f6];
    Vec_02027394 f804;
    u8 pad810[0xbdc - 0x810];
    Light_02027394_Racer_UpdateLighting *fbdc;
    Light_02027394_Racer_UpdateLighting *fbe0;
    u8 padbe4[0xc4c - 0xbe4];
    Light_02027394_Racer_UpdateLighting *fc4c;
};

extern "C" {
extern Vec_02027394 sModelLightDirection;

}

#pragma thumb on

static inline void Set_02027394(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Scale_02027394(s32 *out, const Vec_02027394 *v, fx32 s)
{
    fx32 z = FX_Mul_02027394(v->z, s);
    fx32 y = FX_Mul_02027394(v->y, s);
    fx32 x = FX_Mul_02027394(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02027394(s32 *out, const Vec_02027394 *a, const Vec_02027394 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Copy_02027394(s32 *out, const Vec_02027394 *v)
{
    out[0] = v->x;
    out[1] = v->y;
    out[2] = v->z;
}

static inline Vec_02027394 Normalize_02027394(const Vec_02027394 &v)
{
    Vec_02027394 r(v);
    VEC_Normalize((const VecFx32 *)&r, (VecFx32 *)&r);
    return r;
}

static inline void InitDir_02027394(const Vec_02027394 &t)
{
    Vec_02027394 r(t);
    VEC_Normalize((const VecFx32 *)&r, (VecFx32 *)&r);
    sModelLightDirection = r;
}

static inline void SetLight_02027394(Light_02027394_Racer_UpdateLighting *l, u16 color, Vec_02027394 v)
{
    l->f4c = 0;
    l->f4e = color;
    Copy_02027394((s32 *)&l->f50, &v);
}

void Racer_UpdateLighting(Obj_02027394_Racer_UpdateLighting *o)
{
    Vec_02027394 d;
    u16 color;
    Light_02027394_Racer_UpdateLighting *l;

    if (o->f1cc) {
        Vec_02027394 c, b, a;
        u16 col = o->f1f4;
        Set_02027394((s32 *)&a, FX_Mul_02027394((col & 0x1f) << 12, 0x266),
                     FX_Mul_02027394(((col & 0x3e0) >> 5) << 12, 0x266),
                     FX_Mul_02027394(((col & 0x7c00) >> 10) << 12, 0x266));
        Scale_02027394((s32 *)&b, &o->f804, 0xd9a);
        Add_02027394((s32 *)&c, &b, &a);
        o->f804 = c;
    }
    Scale_02027394((s32 *)&d, &o->f804, (*(Cfg_02027394 *)data_02105dd0).f44);
    if (d.x > 0x1f000) d.x = 0x1f000;
    if (d.x < 0xf000) d.x = 0xa000;
    if (d.y > 0x1f000) d.y = 0x1f000;
    if (d.y < 0xf000) d.y = 0xa000;
    if (d.z > 0x1f000) d.z = 0x1f000;
    if (d.z < 0xf000) d.z = 0xa000;
    color = (u16)((d.x >> 12) | ((d.y >> 12) << 5) | ((d.z >> 12) << 10));
    if (!(sModelLightDirectionGuard & 1)) {
        Vec_02027394 t;
        Set_02027394((s32 *)&t, 0x800, -0x800, 0x1000);
        InitDir_02027394(t);
        sModelLightDirectionGuard |= 1;
    }
    SetLight_02027394(o->f40, color, sModelLightDirection);
    if ((l = o->fc4c) != NULL)
        SetLight_02027394(l, color, sModelLightDirection);
    if ((l = o->fbdc) != NULL)
        SetLight_02027394(l, color, sModelLightDirection);
    if ((l = o->fbe0) != NULL)
        SetLight_02027394(l, color, sModelLightDirection);
}

#pragma thumb reset
