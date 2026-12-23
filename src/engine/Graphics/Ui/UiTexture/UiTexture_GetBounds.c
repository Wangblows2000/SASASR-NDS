// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
} UnkRect_02066b20;
typedef struct {
    u8 pad0[0x1c];
    UnkRect_02066b20 *f1c;
    u8 pad20[0x14];
    s32 f34;
    s32 f38;
} UnkInfo_02066b20;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
} UnkXform_02066b20;
typedef struct {
    u8 pad0[0x30];
    s32 f30;
} UnkRec_02066b20;
typedef struct {
    s32 v[8];
    u8 f20;
    u8 pad21;
    s16 f22;
} UnkOut_02066b20;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} UnkVec_02066b20;
struct UnkObj_02066b20 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    UnkXform_02066b20 f30;
    u8 pad[0xce - 0x30 - sizeof(UnkXform_02066b20)];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    u8 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkRec_02066b20 *f11c;
};
extern "C" void UiRenderer_BuildMatrix(s32 *m, UnkXform_02066b20 *x, s32 w, s32 h);
extern "C" void Mtx43_Concat(s32 *a, s32 *b, u8 *c);
extern "C" void Mtx43_TransformVec4(UnkVec_02066b20 *a, s32 *m, UnkVec_02066b20 *b);
#pragma thumb on
#pragma always_inline on
static inline s32 FxMul_02066b20(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

extern "C" void UiTexture_GetBounds(UnkObj_02066b20 *o, UnkOut_02066b20 *out) {
    UnkVec_02066b20 v[4];
    UnkInfo_02066b20 *info;
    UnkXform_02066b20 *x;
    s32 x0;
    s32 x1;
    UnkRect_02066b20 *r;
    s32 w;
    s32 h;
    s32 y0;
    s32 y1;
    info = (UnkInfo_02066b20 *)o->v31();
    x = &o->f30;
    r = info->f1c;
    w = FxMul_02066b20(info->f34 << 8, x->f14);
    h = FxMul_02066b20(info->f38 * 0xc0, x->f18);
    x0 = -w;
    x1 = FxMul_02066b20(r->fc << 8, x->f14) - w;
    y0 = -h;
    y1 = FxMul_02066b20(r->f10 * 0xc0, x->f18) - h;
    s32 m[12];
    s32 i;
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = 0x1000;
    v[0].w = 0x1000;
    v[1].x = x1;
    v[1].y = y0;
    v[1].z = 0x1000;
    v[1].w = 0x1000;
    v[2].x = x1;
    v[2].y = y1;
    v[2].z = 0x1000;
    v[2].w = 0x1000;
    v[3].x = x0;
    v[3].y = y1;
    v[3].z = 0x1000;
    v[3].w = 0x1000;
    UiRenderer_BuildMatrix(m, x, info->f34, info->f38);
    if (o->fd8 != 0) {
        Mtx43_Concat(m, m, o->fd8 + 0x124);
    }
    for (i = 0; i < 4; i++) {
        Mtx43_TransformVec4(&v[i], m, &v[i]);
        v[i].x >>= 12;
        v[i].y >>= 12;
    }
    out->v[0] = v[0].x;
    out->v[1] = v[0].y;
    out->v[2] = v[1].x;
    out->v[3] = v[1].y;
    out->v[4] = v[2].x;
    out->v[5] = v[2].y;
    out->v[6] = v[3].x;
    out->v[7] = v[3].y;
    out->f20 = o->b0;
    out->f22 = o->f11c->f30;
}
#pragma thumb reset
