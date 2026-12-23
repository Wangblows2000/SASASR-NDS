// flags: -O3,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

static inline fx32 FxMul_0201c668(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

struct Vec_0201c668 {
    fx32 x, y, z;
    Vec_0201c668() {}
    Vec_0201c668 &operator=(const Vec_0201c668 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Vec_0201c668 &operator+=(const Vec_0201c668 &o)
    {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Ent_0201c668 {
    u8 pad0[0xc];
    Vec_0201c668 pos; /* 0x0c */
    Vec_0201c668 vel; /* 0x18 */
    Vec_0201c668 acc; /* 0x24 */
    u8 pad30[0x40 - 0x30];
    s32 time;         /* 0x40 */
    fx32 weight;      /* 0x44 */
    u8 pad48[0x68 - 0x48];
};

typedef struct {
    fx32 f0;
    u8 pad4[4];
    fx32 f8;
    u8 padc[0x14 - 0xc];
    fx32 f14;
} Cfg_0201c668;

extern "C" {
extern Cfg_0201c668 kNetInterpolatorTuning;
fx32 VEC_DotProduct(const Vec_0201c668 *a, const Vec_0201c668 *b);
fx32 FX_Div(fx32 a, fx32 b);
void NetInterpolator_GetPosition(Vec_0201c668 *out, Ent_0201c668 *tab, s32 t, BOOL useAcc);
}

#pragma thumb on

static inline void Scale_0201c668(s32 *out, const Vec_0201c668 *v, fx32 s)
{
    fx32 z = FxMul_0201c668(v->z, s);
    fx32 y = FxMul_0201c668(v->y, s);
    fx32 x = FxMul_0201c668(v->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_0201c668(s32 *out, const Vec_0201c668 *a, const Vec_0201c668 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* Weighted sum of three extrapolated positions, normalised by the total weight. */
void NetInterpolator_GetPosition(Vec_0201c668 *out, Ent_0201c668 *tab, s32 t, BOOL useAcc)
{
    fx32 dt;
    fx32 sum;
    for (u32 k = 0; k < 3; k++) {
        const Ent_0201c668 *e = &tab[k];
        dt = (t - e->time) << 12;
        Vec_0201c668 a;
        Vec_0201c668 b;
        Scale_0201c668((s32 *)&a, &e->vel, dt);
        Add_0201c668((s32 *)&b, &e->pos, &a);
        if (useAcc) {
            Vec_0201c668 ve;
            Vec_0201c668 vd;
            Vec_0201c668 vc;
            Scale_0201c668((s32 *)&vc, &e->acc, dt);
            Scale_0201c668((s32 *)&vd, &vc, dt);
            Scale_0201c668((s32 *)&ve, &vd, kNetInterpolatorTuning.f8);
            if (VEC_DotProduct(&a, &ve) >= 0) {
                b += ve;
            }
        }
        {
            Vec_0201c668 f;
            Scale_0201c668((s32 *)&f, &b, e->weight);
            b = f;
        }
        if (k == 0) {
            *out = b;
        } else {
            *out += b;
        }
    }
    sum = tab[0].weight;
    sum += tab[1].weight;
    sum += tab[2].weight;
    if (kNetInterpolatorTuning.f14 != sum && kNetInterpolatorTuning.f0 != sum) {
        out->x = FX_Div(out->x, sum);
        out->y = FX_Div(out->y, sum);
        out->z = FX_Div(out->z, sum);
    }
}

#pragma thumb reset
