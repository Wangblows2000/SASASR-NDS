// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

extern "C" fx32 FX_Div(fx32 a, fx32 b);

static inline fx32 FxMul_02026e48(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_02026e48 {
    fx32 x, y, z;
    Vec_02026e48() {}
    Vec_02026e48(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_02026e48(const Vec_02026e48 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02026e48 &operator=(const Vec_02026e48 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    Vec_02026e48 operator-(const Vec_02026e48 &o) const
    {
        return Vec_02026e48(x - o.x, y - o.y, z - o.z);
    }
    Vec_02026e48 operator-() const
    {
        return Vec_02026e48(-x, -y, -z);
    }
    Vec_02026e48 operator/(fx32 s) const
    {
        return Vec_02026e48(FX_Div(x, s), FX_Div(y, s), FX_Div(z, s));
    }
    Vec_02026e48 operator*(fx32 s) const
    {
        return Vec_02026e48(FxMul_02026e48(x, s), FxMul_02026e48(y, s), FxMul_02026e48(z, s));
    }
};

struct Racer_02026e48 {
    u8 pad0[4];
    Vec_02026e48 pos;
    struct {
        u8 pad0[0x18];
        Vec_02026e48 dir;
    } f10;
    u8 pad34[0x69c - 0x34];
    s32 f69c;
    u8 pad6a0[0x810 - 0x6a0];
    u8 f810;
    u8 pad811[3];
    s32 f814;
    u8 pad818[0x83c - 0x818];
    s32 f83c;
    u8 pad840[0x924 - 0x840];
    s32 f924;
};

struct Game_02026e48 {
    u8 pad0[0x774];
    s32 n;
    u8 pad778[4];
    s32 f77c;
};

struct Kart_02026e48 {
    const char *name;
    fx32 f4;
    u8 pad8[0x10];
};

struct Param_02026e48 {
    u8 pad0[0x74];
    fx32 f74;
};

extern "C" {
extern Game_02026e48 *gRace;
extern Racer_02026e48 *gRacers[];
extern u32 sRacerCollisionDistanceGuard;
extern Kart_02026e48 kCharacters[];
extern fx32 data_02105e50;
extern fx32 sRacerCollisionDistance;
extern Param_02026e48 data_02105dd0;

fx32 FX_Mul(fx32 a, fx32 b);
fx32 VEC_Distance(const Vec_02026e48 *a, const Vec_02026e48 *b);
fx32 VEC_DotProduct(const Vec_02026e48 *a, const Vec_02026e48 *b);
void Racer_OnRacerCollision(Racer_02026e48 *a, Racer_02026e48 *b, const Vec_02026e48 &v, BOOL flag);
BOOL Racer_CollideWithRacers(Racer_02026e48 *o, Vec_02026e48 *out);
}

#pragma thumb on

static inline void Set_02026e48(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}


static inline Vec_02026e48 Neg_02026e48(const Vec_02026e48 &a)
{
    Vec_02026e48 r;
    fx32 z = -a.z;
    fx32 x = -a.x;
    fx32 y = -a.y;
    ((s32 *)&r)[0] = x;
    ((s32 *)&r)[1] = y;
    ((s32 *)&r)[2] = z;
    return r;
}

static inline Vec_02026e48 Scale_02026e48(const Vec_02026e48 &a, fx32 k)
{
    Vec_02026e48 r;
    Set_02026e48((s32 *)&r, FxMul_02026e48(a.x, k), FxMul_02026e48(a.y, k), FxMul_02026e48(a.z, k));
    return r;
}

static inline fx32 Abs_02026e48(fx32 a)
{
    return a < 0 ? -a : a;
}

#define MAX_02026e48(a, b) ((a) >= (b) ? (a) : (b))

BOOL Racer_CollideWithRacers(Racer_02026e48 *o, Vec_02026e48 *out)
{
    Vec_02026e48 nrm;
    BOOL ret;
    s32 i;

    if (o->f814 == 3 || gRace->f77c == 3) {
        return FALSE;
    }
    ret = FALSE;
    if (o->f810 == 0) {
        return ret;
    }
    for (i = 0; i < gRace->n; i++) {
        Racer_02026e48 *p;
        fx32 dx, dy, dz;
        fx32 d;

        if (!(sRacerCollisionDistanceGuard & 1)) {
            sRacerCollisionDistance = FX_Mul(kCharacters[o->f83c].f4 + kCharacters[gRacers[i]->f83c].f4, data_02105e50);
            sRacerCollisionDistanceGuard |= 1;
        }
        if (i == o->f69c) {
            continue;
        }
        p = gRacers[i];
        if (p->f810 == 0 || p->f814 == 3) {
            continue;
        }
        dx = Abs_02026e48(o->pos.x - p->pos.x);
        dy = Abs_02026e48(o->pos.y - p->pos.y);
        dz = Abs_02026e48(o->pos.z - p->pos.z);
        if (MAX_02026e48(dx, MAX_02026e48(dy, dz)) >= sRacerCollisionDistance) {
            continue;
        }
        d = VEC_Distance(&o->pos, &p->pos);
        if (d >= sRacerCollisionDistance) {
            continue;
        }
        {
            Vec_02026e48 v = p->pos - o->pos;
            if (VEC_DotProduct(&v, (const Vec_02026e48 *)((u8 *)&o->f10 + 0x18)) <= data_02105dd0.f74) {
                continue;
            }
        }
        {
            Vec_02026e48 w;
            Set_02026e48((s32 *)&w, o->pos.x - p->pos.x, o->pos.y - p->pos.y, o->pos.z - p->pos.z);
            nrm = w / d;
            Racer_OnRacerCollision(p, o, Neg_02026e48(nrm), (o->f924 != 0 || o->f814 == 1) ? TRUE : FALSE);
            Racer_OnRacerCollision(o, p, nrm, (p->f924 != 0 || p->f814 == 1) ? TRUE : FALSE);
            if (p->f814 == 3) {
                continue;
            }
            *out = Scale_02026e48(nrm, sRacerCollisionDistance - d);
            ret = TRUE;
        }
    }
    return ret;
}

#pragma thumb reset
