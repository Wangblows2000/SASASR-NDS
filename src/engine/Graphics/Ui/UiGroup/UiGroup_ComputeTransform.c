// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
} UnkInfo_0206202c;

typedef struct {
    s32 m[3][3];
    s32 tx;
    s32 ty;
    s32 f2c;
    u8 col[4];
} UnkXf_0206202c;

struct UnkObj_0206202c {
    W20_VTABLE
    u8 pad4[0x34];
    u8 f38[4];
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4c[4];
    s32 f50;
    u8 pad54[0xd8 - 0x54];
    UnkObj_0206202c *fd8;
    u8 paddc[0x124 - 0xdc];
    UnkXf_0206202c xf;
};

extern "C" s64 FX_CosFx64c(s32 x);
extern "C" s64 FX_SinFx64c(s32 x);
extern "C" void Mtx43_Concat(UnkXf_0206202c *a, UnkXf_0206202c *b, UnkXf_0206202c *c);
extern "C" u8 UiRenderer_MulColor(u8 a, u8 b);

#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_0206202c(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

extern "C" void UiGroup_ComputeTransform(UnkObj_0206202c *o) {
    UnkInfo_0206202c *info;
    s32 c;
    s32 s;
    s32 sx;
    s32 sy;
    s32 a;
    s32 b;
    s32 w;
    s32 h;
    info = (UnkInfo_0206202c *)o->v31();
    c = 0x1000;
    s = 0;
    if (o->f50 != 0) {
        c = (s32)(FX_CosFx64c(o->f50) >> 20);
        s = (s32)(FX_SinFx64c(o->f50) >> 20);
    }
    sx = o->f48;
    a = o->f3c << 8;
    b = o->f40 * 0xc0;
    w = info->f14 << 8;
    h = info->f18 * 0xc0;
    sy = o->f44;
    o->xf.m[0][0] = FxMul_0206202c(c, sy);
    o->xf.m[0][1] = FxMul_0206202c(s, sx);
    o->xf.m[0][2] = 0;
    o->xf.m[1][0] = FxMul_0206202c(-s, sy);
    o->xf.m[1][1] = FxMul_0206202c(c, sx);
    o->xf.m[1][2] = 0;
    o->xf.m[2][0] = 0;
    o->xf.m[2][1] = 0;
    o->xf.m[2][2] = 0x1000;
    o->xf.tx = (a + w - FxMul_0206202c(FxMul_0206202c(w, c) + FxMul_0206202c(h, -s), sy) + 0x800) & 0xfffff000;
    o->xf.ty = (b + h - FxMul_0206202c(FxMul_0206202c(w, s) + FxMul_0206202c(h, c), sx) + 0x800) & 0xfffff000;
    o->xf.f2c = 0;
    o->xf.col[0] = o->f38[0];
    o->xf.col[1] = o->f38[1];
    o->xf.col[2] = o->f38[2];
    o->xf.col[3] = o->f38[3];
    if (o->fd8 != 0) {
        Mtx43_Concat(&o->xf, &o->xf, &o->fd8->xf);
        o->xf.col[0] = UiRenderer_MulColor(o->xf.col[0], o->fd8->xf.col[0]);
        o->xf.col[1] = UiRenderer_MulColor(o->xf.col[1], o->fd8->xf.col[1]);
        o->xf.col[2] = UiRenderer_MulColor(o->xf.col[2], o->fd8->xf.col[2]);
        o->xf.col[3] = UiRenderer_MulColor(o->xf.col[3], o->fd8->xf.col[3]);
        o->f38[0] = o->xf.col[0];
        o->f38[1] = o->xf.col[1];
        o->f38[2] = o->xf.col[2];
        o->f38[3] = o->xf.col[3];
    }
}
#pragma thumb reset
