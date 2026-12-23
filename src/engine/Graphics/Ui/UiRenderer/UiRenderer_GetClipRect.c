// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

typedef struct {
    s32 x;
    s32 y;
} Vec2_02068da4;

typedef struct {
    s32 m[12];
} Mtx_02068da4;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
} Rect_02068da4;

typedef struct {
    u8 pad0[4];
    Rect_02068da4 *rect;
    s32 f8;
    s32 fc;
} Info_02068da4;

struct Obj_02068da4 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    u8 xf[0x44 - 0x30];
    s32 f44;
    s32 f48;
    u8 pad4c[0xd8 - 0x4c];
    u8 *fd8;
};

extern "C" fx32 FX_Div(fx32 a, fx32 b);
extern "C" void UiRenderer_BuildMatrix(Mtx_02068da4 *m, void *x, s32 w, s32 h);
extern "C" void Mtx43_Concat(Mtx_02068da4 *a, Mtx_02068da4 *b, Mtx_02068da4 *c);
extern "C" void Mtx43_TransformPoint2D(Vec2_02068da4 *out, const Mtx_02068da4 *m, const Vec2_02068da4 *v);

#pragma always_inline on
static inline fx32 Mul_02068da4(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

extern "C" void UiRenderer_GetClipRect(Obj_02068da4 *o, Vec2_02068da4 *p0, Vec2_02068da4 *p1)
{
    Vec2_02068da4 v[2];
    Mtx_02068da4 m;
    Mtx_02068da4 t;
    Rect_02068da4 *rect;
    fx32 sy;
    fx32 ty;
    Info_02068da4 *info;
    s32 w;
    s32 h;
    u8 *parent;
    fx32 sx;
    s32 iw;
    s32 ih;
    u32 i;

    if (o == NULL) {
        p0->x = 0;
        p0->y = 0;
        p1->x = 0x100;
        p1->y = 0xc0;
        return;
    }
    parent = o->fd8;
    info = (Info_02068da4 *)o->v31();
    rect = info->rect;
    w = rect->fc << 8;
    h = rect->f10 * 0xc0;
    iw = info->f8 << 8;
    ih = info->fc * 0xc0;
    sx = FX_Div(o->f44 << 8, w);
    sy = FX_Div(o->f48 * 0xc0, h);
    ty = Mul_02068da4(ih, sy);
    v[0].y = -ty;
    v[0].x = -Mul_02068da4(iw, sx);
    v[1].x = Mul_02068da4(w - iw, sx);
    v[1].y = Mul_02068da4(h - ty, sy);
    UiRenderer_BuildMatrix(&m, o->xf, info->f8, info->fc);
    m.m[0] = 0x1000;
    m.m[1] = 0;
    m.m[3] = 0;
    m.m[4] = 0x1000;
    if (parent != NULL) {
        t = *(Mtx_02068da4 *)(parent + 0x124);
        Mtx43_Concat(&m, &m, &t);
    }
    for (i = 0; i < 2; i++) {
        Mtx43_TransformPoint2D(&v[i], &m, &v[i]);
        *(s32 *)&v[i] >>= 12;
        v[i].y >>= 12;
    }
    p0->y = v[0].y;
    p0->x = v[0].x;
    p1->y = v[1].y;
    p1->x = v[1].x;
}
