// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Math/UiMath.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Info_02068da4 Info_02068da4;
typedef struct Mtx_02068da4 Mtx_02068da4;
typedef struct Rect_02068da4 Rect_02068da4;

struct Mtx_02068da4 {
    s32 m[12];
};

struct Rect_02068da4 {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
};

struct Info_02068da4 {
    u8 pad0[4];
    Rect_02068da4 *rect;
    s32 f8;
    s32 fc;
};

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};

struct Obj_02068da4 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    u8 xf[0x44 - 0x30];
    s32 f44;
    s32 f48;
    u8 pad4c[0xd8 - 0x4c];
    u8 *fd8;
};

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
    sx = ((fx32 (*)(fx32, fx32))FX_Div)(o->f44 << 8, w);
    sy = ((fx32 (*)(fx32, fx32))FX_Div)(o->f48 * 0xc0, h);
    ty = Mul_02068da4(ih, sy);
    v[0].y = -ty;
    v[0].x = -Mul_02068da4(iw, sx);
    v[1].x = Mul_02068da4(w - iw, sx);
    v[1].y = Mul_02068da4(h - ty, sy);
    UiRenderer_BuildMatrix((s32 *)&m, (UnkXform_02067c40 *)o->xf, info->f8, info->fc);
    m.m[0] = 0x1000;
    m.m[1] = 0;
    m.m[3] = 0;
    m.m[4] = 0x1000;
    if (parent != NULL) {
        t = *(Mtx_02068da4 *)(parent + 0x124);
        Mtx43_Concat((s32)&m, (s32)&m, (s32)&t);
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
