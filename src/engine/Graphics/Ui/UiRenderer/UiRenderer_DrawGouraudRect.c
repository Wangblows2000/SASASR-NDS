// cc: dsi/1.2
// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { s32 x, y; } Vec2_020681b0;
typedef struct { u16 v[4]; } Idx_020681b0;
typedef struct { s16 x, y, z; u8 pad6[6]; u16 color; u16 padE; } Vtx_020681b0;
typedef struct { u8 pad0[0x28]; u8 r, g, b, a; } Col_020681b0;
typedef struct { u8 r, g, b, a; } Col4_020681b0;

typedef struct {
    u8 pad0[0x14];
    fx32 sx;
    fx32 sy;
    u8 pad1c[0x28 - 0x1c];
    Col4_020681b0 col[4];
} Obj_020681b0;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
} Rect_020681b0;

typedef struct {
    u8 pad0[0xc];
    Rect_020681b0 *rect;
    u8 pad10[0x1c - 0x10];
    void *f1c;
    s32 w;
    s32 h;
} Info_020681b0;

typedef struct {
    u8 pad0[0x38];
    Col4_020681b0 c;
    u8 pad3c[0x124 - 0x3c];
    s32 m[9];
    s32 tx;
    s32 ty;
} Parent_020681b0;

typedef struct { s32 m[9]; s32 tx; s32 ty; s32 pad; } Mtx_020681b0;

typedef struct { u32 pad0; s32 z; } State_020681b0;

extern Idx_020681b0 kGouraudCornerOrder;
extern State_020681b0 sUiRenderState;
extern u32 gUiDevice_polygonId;

void UiRenderer_BuildMatrix(Mtx_020681b0 *m, Obj_020681b0 *o, s32 w, s32 h);
BOOL UiRenderer_IsTranslationOnly(const void *m);
void Mtx43_Concat(Mtx_020681b0 *a, Mtx_020681b0 *b, void *c);
s32 UiRenderer_MulColorTo5Bit(u32 a, u32 b);
void Mtx43_TransformPoint2D(Vec2_020681b0 *out, const Mtx_020681b0 *m, const Vec2_020681b0 *v);
void UiDevice_BeginObject(void *p);
void UiDevice_DrawQuad(Vtx_020681b0 *v, s32 alpha, s32 a, s32 b, s32 c, s32 d);

#define GX_RGB_020681b0(r, g, b) ((r) | ((g) << 5) | ((b) << 10))

#pragma always_inline on
static inline fx32 Mul_020681b0(fx32 a, fx32 b)
{
    return (fx32)(((s64)a * b + 0x800) >> 12);
}

void UiRenderer_DrawGouraudRect(const Obj_020681b0 *o, Parent_020681b0 *parent, Info_020681b0 *info)
{
    s32 h;
    s32 ry;
    s32 y0;
    s32 sx;
    Rect_020681b0 *rect;
    s32 sy;
    s32 rx;
    s32 x1;
    s32 x0;
    s32 w;
    s32 y1;
    u8 a;
    Vec2_020681b0 v[4];
    Mtx_020681b0 m;
    Vtx_020681b0 e[4];
    Idx_020681b0 idx;
    s32 alpha;
    s32 n;
    s32 i;
    BOOL culled = FALSE;

    rect = info->rect;
    y1 = rect->f10;
    a = o->col[0].a;
    x1 = rect->fc;
    sx = o->sx;
    sy = o->sy;
    w = info->w << 8;
    w = Mul_020681b0(w, sx);
    h = Mul_020681b0((info->h * 0xc0), sy);
    rx = ((x1 << 8) + 0x800) & ~0xfff;
    ry = (y1 * 0xc0) + 0x800;
    x0 = -w;
    v[0].x = x0;
    v[3].x = x0;
    x1 = ((Mul_020681b0(rx, sx)) - w) + 0x800;
    v[1].x = (x1 & ~0xfff);
    v[2].x = (x1 & ~0xfff);
    y0 = -h;
    v[0].y = y0;
    v[1].y = y0;
    y1 = (((Mul_020681b0((ry & ~0xfff), sy)) - h) + 0x800) & ~0xfff;
    v[2].y = y1;
    v[3].y = y1;
    UiRenderer_BuildMatrix(&m, o, info->w, info->h);
    if (parent != NULL) {
        if (UiRenderer_IsTranslationOnly(parent->m)) {
            s32 x = *(volatile s32 *)&m.tx + parent->tx;
            s32 y = *(volatile s32 *)&m.ty + parent->ty;
            m.tx = x;
            m.ty = y;
        } else {
            Mtx43_Concat(&m, &m, parent->m);
        }
        alpha = UiRenderer_MulColorTo5Bit(a, parent->c.a);
    } else {
        alpha = (a * 31) / 255u;
    }
    if (UiRenderer_IsTranslationOnly(&m)) {
        v[0].x += m.tx;
        v[0].y += m.ty;
        v[1].x += m.tx;
        v[1].y += m.ty;
        v[2].x += m.tx;
        v[2].y += m.ty;
        v[3].x += m.tx;
        v[3].y += m.ty;
        culled = (v[0].x >= 0xff000 || v[1].x < 0 || v[0].y >= 0x17f000 || v[2].y < 0);
    } else {
        for (i = 0; i < 4; i++) {
            Mtx43_TransformPoint2D(&v[i], &m, &v[i]);
        }
    }
    idx = kGouraudCornerOrder;
    for (n = 0; n < 4; n++) {
        e[n].x = (v[n].x + 0x800) >> 8;
        e[n].y = (v[n].y + 0x800) >> 8;
        e[n].z = *(s32 *)((u32)&sUiRenderState + 4);
        if (parent == NULL) {
            Col_020681b0 *c = (Col_020681b0 *)((u8 *)o + idx.v[n] * 4);
            s16 b = (c->b * 31) / 255;
            s16 r = (c->r * 31) / 255;
            s16 g = (c->g * 31) / 255;
            e[n].color = GX_RGB_020681b0(r, g, b);
        } else {
            u32 r = UiRenderer_MulColorTo5Bit(((Col_020681b0 *)((u8 *)o + idx.v[n] * 4))->r, parent->c.r);
            u32 g = UiRenderer_MulColorTo5Bit(((Col_020681b0 *)((u8 *)o + idx.v[n] * 4))->g, parent->c.g);
            u32 b = UiRenderer_MulColorTo5Bit(((Col_020681b0 *)((u8 *)o + idx.v[n] * 4))->b, parent->c.b);
            e[n].color = GX_RGB_020681b0(r, g, b);
        }
    }
    UiDevice_BeginObject(info->f1c);
    UiDevice_DrawQuad(e, alpha, 0, 0, 0, 0);
    gUiDevice_polygonId = (gUiDevice_polygonId + 1) & 0x3f;
}
