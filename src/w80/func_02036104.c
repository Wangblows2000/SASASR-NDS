#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_02036104;
typedef struct { fx32 m[9]; } Mtx33_02036104;

typedef struct {
    u8 pad0[4];
    Vec_02036104 pos;
    Mtx33_02036104 f10;
    u8 pad34[0xd8 - 0x34];
    Mtx33_02036104 fd8;
    Vec_02036104 dir;
    fx32 f108;
    s32 f10c;
    s32 f110;
    u8 pad114[4];
    fx32 f118;
} Obj_02036104;

extern s32 data_021071ac[];
extern s16 data_020fe5b8[];

fx32 func_020ce1a4(fx32 a, fx32 b);
void func_020cc738(Mtx33_02036104 *out, const Vec_02036104 *axis, fx32 s, fx32 c);
void func_01ffeb98(const void *a, const Mtx33_02036104 *b, Mtx33_02036104 *ab);


static inline fx32 Mul_02036104(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800) >> 12);
}

static inline void SetV_02036104(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Scale_02036104(s32 *out, const s32 *in, fx32 s)
{
    SetV_02036104(out, Mul_02036104(in[0], s), Mul_02036104(in[1], s), Mul_02036104(in[2], s));
}

static inline s32 Min_02036104(s32 a, s32 b)
{
    return *((a <= b) ? &a : &b);
}

static inline Vec_02036104 *Row_02036104(Mtx33_02036104 *m, int i)
{
    return (Vec_02036104 *)&m->m[i * 3];
}

#pragma thumb on

void func_02036104(Obj_02036104 *o)
{
    Mtx33_02036104 mtx;
    Vec_02036104 b;
    Vec_02036104 a;
    fx32 s;
    fx32 r;
    s32 one;
    s32 t;
    u16 idx;
    fx32 f;

    if (--o->f10c == 0) {
        o->f10c = 220;
        o->f108 = -o->f108;
        o->f118 = -o->f118;
    }
    t = o->f10c;
    if (t > 110) {
        t = 220 - t;
    }
    s = (t << 12) / 30;
    s = *((s <= 0x1000) ? &s : (one = 0x1000, &one));
    r = s;
    f = o->f108;
    Scale_02036104((s32 *)&a, (s32 *)&o->dir, f);
    Scale_02036104((s32 *)&b, (s32 *)&a, r);
    o->pos.x += b.x;
    o->pos.y += b.y;
    o->pos.z += b.z;
    o->f110 += func_020ce1a4(o->f118, s);
    if (o->f110 > data_021071ac[15]) {
        o->f110 -= 0x6488;
    } else if (o->f110 < data_021071ac[2]) {
        o->f110 += 0x6488;
    }
    idx = (u16)(((s64)o->f110 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    func_020cc738(&mtx, Row_02036104(&o->fd8, 2), data_020fe5b8[(idx >> 4) * 2], data_020fe5b8[(idx >> 4) * 2 + 1]);
    func_01ffeb98(&o->fd8, &mtx, &o->f10);
}

#pragma thumb reset
