#include <nitro/types.h>
#pragma thumb on
typedef struct { u16 h0; u8 b2; u8 pad3; u16 h4; u8 pad6[2]; s32 f8; s32 fc; } UnkSrc_02033264;
typedef struct {
    u8 pad[0x160];
    s32 f160;
    u8 pad164[4];
    UnkSrc_02033264 *f168;
    u16 h16c;
    u8 b16e;
    u8 pad16f;
    u16 h170;
    u8 pad172[2];
    s32 f174;
    s32 f178;
    u16 h17c;
    u8 b17e;
    u8 pad17f;
    u16 h180;
    u8 pad182[2];
    s32 f184;
    s32 f188;
    s32 idx;
    s32 t;
} UnkObj_02033264;
typedef struct { u8 pad[0x28]; s32 f28; } UnkG_02033264;
typedef struct { u8 pad[8]; s32 f8; } UnkD_02033264;
typedef struct { fx32 x, y, z; } UnkVec_02033264;
extern UnkG_02033264 *data_027e0098;
extern UnkD_02033264 data_02106ea8;
void func_02039010(void *, u8, u16, s32, s32);
void func_02038ff8(void *, u16);
fx32 func_020ce1a4(fx32, fx32);

static inline fx32 FxMul_02033264(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void ScaleColor_02033264(UnkVec_02033264 *v, u16 c, fx32 s)
{
    ((fx32 *)v)[0] = FxMul_02033264((c & 0x1f) << 12, s);
    ((fx32 *)v)[1] = FxMul_02033264(((c & 0x3e0) >> 5) << 12, s);
    ((fx32 *)v)[2] = FxMul_02033264(((c & 0x7c00) >> 10) << 12, s);
}

static inline u16 Blend_02033264(u16 own, u16 src, fx32 t)
{
    UnkVec_02033264 c, b, a;
    ScaleColor_02033264(&a, src, 0x1000 - t);
    ScaleColor_02033264(&b, own, t);
    ((fx32 *)&c)[2] = b.z + a.z;
    ((fx32 *)&c)[1] = b.y + a.y;
    ((fx32 *)&c)[0] = b.x + a.x;
    return (u16)((c.x >> 12) | ((c.y >> 12) << 5) | ((c.z >> 12) << 10));
}

void func_02033264(UnkObj_02033264 *o)
{
    s32 t;
    fx32 own, src;
    UnkSrc_02033264 *s;
    if (*(volatile s32 *)&o->t == 0 || o->f160 == 0) {
        return;
    }
    o->t -= 0x66;
    if (o->t <= data_02106ea8.f8) {
        o->t = 0;
        s = &o->f168[o->idx];
        o->h16c = s->h0;
        o->b16e = s->b2;
        o->h170 = s->h4;
        o->f174 = s->f8;
        o->f178 = s->fc;
        func_02039010(data_027e0098, o->b16e, o->h170, o->f174, o->f178);
        func_02038ff8(data_027e0098, o->h16c);
        return;
    }
    o->h16c = Blend_02033264(o->h17c, o->f168[o->idx].h0, o->t);
    o->h170 = Blend_02033264(o->h180, o->f168[o->idx].h4, o->t);
    if (o->b17e) {
        own = o->f184 << 12;
    } else {
        own = data_027e0098->f28 * 5;
    }
    s = &o->f168[o->idx];
    if (s->b2) {
        src = s->f8 << 12;
    } else {
        src = data_027e0098->f28 * 5;
    }
    src = func_020ce1a4(src, 0x1000 - o->t);
    own = func_020ce1a4(own, o->t);
    o->f174 = (own + src) >> 12;
    src = func_020ce1a4(o->f168[o->idx].fc << 12, 0x1000 - o->t);
    own = func_020ce1a4(o->f188 << 12, o->t);
    o->f178 = (own + src) >> 12;
    o->b16e = (o->b17e || o->f168[o->idx].b2) ? 1 : 0;
    func_02039010(data_027e0098, o->b16e, o->h170, o->f174, o->f178);
    func_02038ff8(data_027e0098, o->h16c);
}
#pragma thumb reset
