// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_01ffe95c;
typedef struct { Vec_01ffe95c r[3]; } Mtx_01ffe95c;

extern "C" {
void VEC_CrossProduct(const Vec_01ffe95c *a, const Vec_01ffe95c *b, Vec_01ffe95c *out);
void VEC_Normalize(const Vec_01ffe95c *a, Vec_01ffe95c *b);
void Mtx33_Lerp(const Mtx_01ffe95c *a, const Mtx_01ffe95c *b, fx32 t, Mtx_01ffe95c *out);
}

static inline fx32 FxMul_01ffe95c(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800LL) >> 12);
}

static inline void Scale_01ffe95c(s32 *o, const Vec_01ffe95c *v, fx32 s)
{
    fx32 rz = FxMul_01ffe95c(v->z, s);
    fx32 ry = FxMul_01ffe95c(v->y, s);
    fx32 rx = FxMul_01ffe95c(v->x, s);
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline void Add_01ffe95c(s32 *o, const Vec_01ffe95c *a, const Vec_01ffe95c *b)
{
    fx32 rz = a->z + b->z;
    fx32 ry = a->y + b->y;
    fx32 rx = a->x + b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

void Mtx33_Lerp(const Mtx_01ffe95c *a, const Mtx_01ffe95c *b, fx32 t, Mtx_01ffe95c *out)
{
    Vec_01ffe95c x;
    Vec_01ffe95c y;
    Vec_01ffe95c z;
    fx32 s = 0x1000 - t;
    {
        Vec_01ffe95c p;
        Vec_01ffe95c q;
        Scale_01ffe95c((s32 *)&q, &b->r[0], t);
        Scale_01ffe95c((s32 *)&p, &a->r[0], s);
        Add_01ffe95c((s32 *)&x, &p, &q);
    }
    VEC_Normalize(&x, &x);
    {
        Vec_01ffe95c p;
        Vec_01ffe95c q;
        Scale_01ffe95c((s32 *)&q, &b->r[1], t);
        Scale_01ffe95c((s32 *)&p, &a->r[1], s);
        Add_01ffe95c((s32 *)&y, &p, &q);
    }
    VEC_Normalize(&y, &y);
    VEC_CrossProduct(&x, &y, &z);
    VEC_Normalize(&z, &z);
    VEC_CrossProduct(&z, &x, &y);
    VEC_Normalize(&y, &y);
    out->r[0].x = x.x;
    out->r[0].y = x.y;
    out->r[0].z = x.z;
    out->r[1].x = y.x;
    out->r[1].y = y.y;
    out->r[1].z = y.z;
    out->r[2].x = z.x;
    out->r[2].y = z.y;
    out->r[2].z = z.z;
}
