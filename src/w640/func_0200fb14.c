#include <nitro/types.h>
#include <w13/rand.h>

typedef struct { fx32 x, y, z; } Vec_0200fb14;

typedef struct {
    u8 pad0[0x10];
    Vec_0200fb14 pos;
    u16 col;
    u8 pad1e[2];
    s32 alpha;
    s32 scale;
} UnkOut_0200fb14;

typedef struct {
    u8 pad0[4];
    Vec_0200fb14 pos;
    u8 pad10[0x40];
    s32 timer;
    s32 scale;
    s32 scaleVel;
    s32 life;
    s32 decay;
    u16 c0;
    u16 c1;
    UnkOut_0200fb14 *out;
} UnkObj_0200fb14;

typedef struct {
    s32 min;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkCfg_0200fb14;

typedef struct { u16 c[8]; } UnkTab_0200fb14;

extern UnkCfg_0200fb14 data_02103f50;
extern UnkRand_w13 data_02115134;
extern const UnkTab_0200fb14 data_020ec2f8;

#define COL_R(c) (((c) & 0x1f) << 12)
#define COL_G(c) ((((c) & 0x3e0) >> 5) << 12)
#define COL_B(c) ((((c) & 0x7c00) >> 10) << 12)

static inline fx32 FxMul_0200fb14(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline fx32 FxMulL_0200fb14(s64 a, s64 b)
{
    return (fx32)(((u64)a * (u64)b + 0x800ULL) >> 12);
}

static inline void ScaleColor_0200fb14(Vec_0200fb14 *v, u16 c, s64 k)
{
    ((fx32 *)v)[0] = FxMulL_0200fb14(COL_R(c), k);
    ((fx32 *)v)[1] = FxMulL_0200fb14(COL_G(c), k);
    ((fx32 *)v)[2] = FxMulL_0200fb14(COL_B(c), k);
}

#pragma thumb on
#pragma opt_propagation off
void func_0200fb14(UnkObj_0200fb14 *o)
{
    u16 col;
    s32 a;
    s32 scale;

    if (o->life != 0) {
        o->scale += o->scaleVel;
        o->life = *(volatile s32 *)&o->life - o->decay;
        if (o->life <= data_02103f50.min) {
            o->life = 0;
            o->timer = Rand32_w13(&data_02115134, 0x14) + 0x14;
        }
    } else if (--o->timer == 0) {
        UnkTab_0200fb14 tab;
        o->life = Rand32_w13(&data_02115134, 0x1800) + 0x2000;
        o->decay = Rand32_w13(&data_02115134, 0x52) + 0x52;
        o->scale = 0;
        o->scaleVel = Rand32_w13(&data_02115134, 0x800) + 0x2800;
        tab = data_020ec2f8;
        o->c0 = tab.c[Rand32_w13(&data_02115134, 8)];
        o->c1 = tab.c[Rand32_w13(&data_02115134, 8)];
    }
    if (o->life < data_02103f50.fc) {
        Vec_0200fb14 v1;
        fx32 z, y, x;
        s32 t, r, g, b;
        u16 c = o->c0;
        s64 inv; /* 64-bit: decides which values CW spills */

        r = COL_R(c);
        g = COL_G(c);
        b = COL_B(c);
        t = o->life >> 1;
        x = FxMul_0200fb14(r, t);
        y = FxMul_0200fb14(g, t);
        z = FxMul_0200fb14(b, t);
        inv = 0x1000 - t;
        ScaleColor_0200fb14(&v1, o->c1, inv);
        {
            fx32 cx = x + v1.x, cy = y + v1.y, cz = z + v1.z;
            col = (u16)((cx >> 12) | ((cy >> 12) << 5) | ((cz >> 12) << 10));
        }
    } else {
        col = o->c0;
    }
    scale = o->scale;
    a = (o->life * data_02103f50.f8) >> 12;
    a = (a <= 0x1f) ? (o->life * data_02103f50.f4) >> 12 : 0x1f;
    {
        UnkOut_0200fb14 *p = o->out;
        p->pos.x = o->pos.x;
        p->pos.y = o->pos.y;
        p->pos.z = o->pos.z;
        p->col = col;
        p->alpha = a;
        p->scale = scale;
    }
}
#pragma opt_propagation reset
#pragma thumb reset
