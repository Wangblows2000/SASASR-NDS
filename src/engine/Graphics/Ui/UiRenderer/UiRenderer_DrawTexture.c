// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0211aea8-0x0211aeb4
#include <nitro/types.h>
#include <w20/obj.h>

typedef struct {
    u32 f0;
    u8 pad4[4];
    u16 f8;
    u16 fa;
} UnkTex_02067d3c;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    s32 f10;
} UnkRect_02067d3c;

typedef struct {
    u8 pad0[0x14];
    UnkTex_02067d3c *f14;
    u8 pad18[4];
    UnkRect_02067d3c *f1c;
    u8 pad20[0x14];
    s32 f34;
    s32 f38;
} UnkInfo_02067d3c;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 padc[8];
    s32 f14;
    s32 f18;
} UnkXform_02067d3c;

typedef struct {
    u8 pad0[0x38];
    u8 f38;
    u8 f39;
    u8 f3a;
    u8 f3b;
    u8 pad3c[0x124 - 0x3c];
    u8 f124[0x24];
    s32 f148;
    s32 f14c;
} UnkParent_02067d3c;

struct UnkSrc_02067d3c {
    W20_VTABLE
};

typedef struct {
    s32 x;
    s32 y;
} UnkPt_02067d3c;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    u32 uv;
    u16 color;
    u8 pade[2];
} UnkVtx_02067d3c;

typedef struct {
    s32 scale;
    s32 f4;
    s32 f8;
} UnkState_02067d3c;

UnkState_02067d3c sUiRenderState;
extern u32 gUiDevice_polygonId;

extern "C" {
s32 UiRenderer_MulColorTo5Bit(u8 a, u8 b);
void UiRenderer_BuildMatrix(s32 *m, const UnkXform_02067d3c *x, s32 w, s32 h);
BOOL UiRenderer_IsTranslationOnly(const void *m);
void Mtx43_Concat(s32 *a, s32 *b, const void *c);
void Mtx43_TransformPoint2D(UnkPt_02067d3c *a, s32 *m, UnkPt_02067d3c *b);
void *__clear(void *p, u32 n);
void UiDevice_BeginObject(void *);
void UiDevice_DrawQuad(UnkVtx_02067d3c *v, s32 alpha, s32 n, UnkTex_02067d3c *tex, u32 e, u16 *f);
}

#pragma always_inline on
static inline s32 FxMul_02067d3c(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern "C" void UiRenderer_DrawTexture(const UnkXform_02067d3c *a, const UnkParent_02067d3c *p, UnkSrc_02067d3c *src, u32 e, u16 *f) {
    UnkPt_02067d3c pts[4];
    s32 m[12];
    u32 uv[4];
    UnkVtx_02067d3c vtx[4];
    s32 z;
    s32 sx;
    s32 y0;
    s32 w;
    UnkInfo_02067d3c *info;
    s32 ox;
    s32 alpha;
    u16 color;
    s32 oy;
    UnkTex_02067d3c *tex;
    s32 y1;
    s32 h;
    s32 x0;
    s32 x1;
    UnkRect_02067d3c *rc;
    s32 r;
    s32 g;
    s32 b;
    s32 i;
    u8 al;
    u8 cr;
    u8 cg;
    u8 cb;

    info = (UnkInfo_02067d3c *)src->v31();
    tex = info->f14;
    al = a->fb;
    if (tex == 0) {
        return;
    }
    cr = a->f8;
    cg = a->f9;
    cb = a->fa;
    if (p != 0) {
        r = UiRenderer_MulColorTo5Bit(a->f8, p->f38);
        g = UiRenderer_MulColorTo5Bit(a->f9, p->f39);
        b = UiRenderer_MulColorTo5Bit(a->fa, p->f3a);
        color = r | (g << 5) | (b << 10);
        alpha = UiRenderer_MulColorTo5Bit(a->fb, p->f3b);
    } else {
        color = (u16)(cr * 31 / 255 | ((cg * 31 / 255) << 5) | ((cb * 31 / 255) << 10));
        alpha = al * 31 / 255;
    }
    if (alpha == 0) {
        return;
    }
    rc = info->f1c;
    w = ((rc->fc << 8) + 0x800) & ~0xfff;
    h = ((rc->f10 * 0xc0) + 0x800) & ~0xfff;
    ox = info->f34 << 8;
    sx = a->f14;
    oy = info->f38 * 0xc0;
    if (sx == 0x1000) {
        x0 = -ox;
        x1 = w - ox;
    } else {
        ox = FxMul_02067d3c(ox, sx);
        x1 = FxMul_02067d3c(w, sx) - ox;
        x0 = -ox;
    }
    if (a->f18 == 0x1000) {
        y0 = -oy;
        y1 = h - oy;
    } else {
        oy = FxMul_02067d3c(oy, a->f18);
        y1 = FxMul_02067d3c(h, a->f18) - oy;
        y0 = -oy;
    }
    pts[0].x = x0;
    pts[0].y = y0;
    pts[1].x = x1;
    pts[1].y = y0;
    pts[2].x = x1;
    pts[2].y = y1;
    pts[3].x = x0;
    pts[3].y = y1;
    UiRenderer_BuildMatrix(m, a, info->f34, info->f38);
    if (p != 0) {
        if (UiRenderer_IsTranslationOnly(p->f124)) {
            s32 ty;
            s32 tx;
            tx = *(volatile s32 *)&m[9] + p->f148;
            ty = *(volatile s32 *)&m[10] + p->f14c;
            m[9] = tx;
            m[10] = ty;
        } else {
            Mtx43_Concat(m, m, p->f124);
        }
    }
    if (UiRenderer_IsTranslationOnly(m)) {
        pts[0].x += m[9];
        pts[0].y += m[10];
        pts[1].x += m[9];
        pts[1].y += m[10];
        pts[2].x += m[9];
        pts[2].y += m[10];
        pts[3].x += m[9];
        pts[3].y += m[10];
    } else {
        for (i = 0; i < 4; i++) {
            Mtx43_TransformPoint2D(&pts[i], m, &pts[i]);
        }
    }
    __clear(uv, sizeof(uv));
    uv[1] = (u16)(s16)(tex->f8 << 4);
    uv[2] = (u16)(s16)(tex->f8 << 4) | ((u16)(s16)(tex->fa << 4) << 16);
    uv[3] = (u16)(s16)(tex->fa << 4) << 16;
    z = sUiRenderState.f4;
    for (i = 0; i < 4; i++) {
        if (tex->f0 == 0x627b067e) {
            vtx[i].x = pts[i].x >> 8;
            vtx[i].y = pts[i].y >> 8;
        } else {
            vtx[i].x = (pts[i].x + 0x800) >> 8;
            vtx[i].y = (pts[i].y + 0x800) >> 8;
        }
        vtx[i].z = (s16)z;
        vtx[i].color = color;
        vtx[i].uv = uv[i];
    }
    *f = 0;
    UiDevice_BeginObject((void *)src->v32());
    UiDevice_DrawQuad(vtx, alpha, 1, tex, e, f);
    gUiDevice_polygonId = (gUiDevice_polygonId + 1) & 0x3f;
}
