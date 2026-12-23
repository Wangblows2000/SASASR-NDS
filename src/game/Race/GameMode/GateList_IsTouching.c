#include <nitro/types.h>

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} Vec_02020fd0;

typedef struct {
    fx32 m[3][3];
} Mtx_02020fd0;

typedef struct {
    u32 f0;
    Vec_02020fd0 pos;           /* 0x004 */
    Mtx_02020fd0 mtx;           /* 0x010 */
    fx32 f34;                   /* 0x034 */
    u8 pad38[0x83c - 0x38];
    s32 type;                   /* 0x83c */
    u8 pad840[0xa60 - 0x840];
    Vec_02020fd0 base;          /* 0xa60 */
} UnkObj_02020fd0;

typedef struct {
    u32 f0;
    fx32 radius;
    u8 pad8[0x10];
} UnkTab_02020fd0;

extern UnkTab_02020fd0 kCharacters[];
fx32 FX_Mul(fx32 a, fx32 b);
BOOL Segment_IntersectsSphere(const Vec_02020fd0 *p, fx32 r, const Vec_02020fd0 *s0, const Vec_02020fd0 *s1, fx32 r2);

static inline fx32 FxMul_02020fd0(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Up_02020fd0(const Mtx_02020fd0 *m, s32 *out, fx32 s)
{
    const Vec_02020fd0 *r = (const Vec_02020fd0 *)((u32)m->m[1]);
    fx32 z = FxMul_02020fd0(r->z, s);
    fx32 y = FxMul_02020fd0(r->y, s);
    fx32 x = FxMul_02020fd0(r->x, s);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Add_02020fd0(s32 *out, const Vec_02020fd0 *a, const Vec_02020fd0 *b)
{
    fx32 z = a->z + b->z;
    fx32 y = a->y + b->y;
    fx32 x = a->x + b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_02020fd0(s32 *out, const Vec_02020fd0 *a, const Vec_02020fd0 *b)
{
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

#pragma thumb on

BOOL GateList_IsTouching(void *unused, UnkObj_02020fd0 *b, UnkObj_02020fd0 *a)
{
    Vec_02020fd0 posA;
    Vec_02020fd0 posB;
    Vec_02020fd0 velA;
    Vec_02020fd0 velB;
    Vec_02020fd0 d;
    fx32 sa;
    fx32 sb;

    sa = FX_Mul(0x38000, a->f34);
    Up_02020fd0(&a->mtx, (s32 *)&velA, sa);
    Add_02020fd0((s32 *)&posA, &a->pos, &velA);
    sb = (*(UnkTab_02020fd0 *)((u32)&kCharacters[b->type])).radius;
    Up_02020fd0(&b->mtx, (s32 *)&velB, sb);
    Add_02020fd0((s32 *)&posB, &b->pos, &velB);
    Sub_02020fd0((s32 *)&d, &posB, (Vec_02020fd0 *)((u32)&b->base));
    return Segment_IntersectsSphere(&posA, sa, &d, &posB, sb);
}

#pragma thumb reset
