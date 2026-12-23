// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    s32 m[12];
} Mtx_02068574;

typedef struct {
    s32 x;
    s32 y;
} Pt_02068574;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 pad6;
    u32 uv;
    u16 color;
    u16 padE;
} Vtx_02068574;

typedef struct {
    u8 pad0[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 padc[0x14 - 0xc];
    s32 f14;
    s32 f18;
} Font_02068574;

typedef struct {
    u8 pad0[0x38];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad3c[0x124 - 0x3c];
    Mtx_02068574 mtx;
} Style_02068574;

typedef struct {
    u8 pad0[0x14];
    s32 lineH;
} Face_02068574;

typedef struct {
    u8 pad0[0x14];
    Face_02068574 *face;
    u16 *str;
    u8 pad1c[0x24 - 0x1c];
    s32 f24;
    u16 align;
    u8 f2a;
    u8 f2b;
    s32 f2c;
    u8 pad30[0x38 - 0x30];
    s32 f38;
    s32 f3c;
    s32 f40;
} Ctx_02068574;

typedef struct {
    s32 key;
    u8 pad4[2];
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    s16 ox;
    s16 adv;
    s16 oy;
    s16 f14;
} Glyph_02068574;

struct Src_02068574 {
    virtual void Get(u16 **out);
};

typedef struct {
    u8 pad0[4];
    s32 f4;
} Z_02068574;

extern "C" {
extern u16 sDrawTextUtf8[];
extern u16 sDrawTextUtf16[];
extern u8 gUiFonts[];
extern u8 gUiTextures[];
extern Z_02068574 sUiRenderState;
extern u32 gUiDevice_polygonId;
void UiDevice_BeginObject(s32 a);
s32 UiRenderer_MulColorTo5Bit(s32 c, s32 s);
void UiRenderer_BuildMatrix(Mtx_02068574 *m, Font_02068574 *f, s32 a, s32 b);
s32 FX_Mul_UiText(s32 a, s32 b);
BOOL UiRenderer_IsTranslationOnly(const Mtx_02068574 *m);
void Mtx43_Concat(Mtx_02068574 *a, Mtx_02068574 *b, const Mtx_02068574 *c);
void memset(void *p, s32 v, u32 n);
void Text_Utf8ToUtf16(u16 *dst, u16 *src);
void UiRenderer_GetClipRect(s32 a, Pt_02068574 *lo, Pt_02068574 *hi);
void UiFontList_WrapText(void *d, Face_02068574 *f, u16 *a, u16 *b, s32 w, s32 x);
s32 UiFontList_GetTextWidth(void *d, Face_02068574 *f, u16 *s);
fx32 FX_Div(fx32 a, fx32 b);
u32 UiRenderer_GetLineLength(u16 *s);
s32 UiFontList_GetLineWidth(void *d, Face_02068574 *f, u16 *s);
Glyph_02068574 *UiFontList_GetGlyph(void *d, Face_02068574 *f, u16 c);
void *UiTextureList_FindTexture(void *d, s32 key);
s32 UiFontList_GetKerning(void *d, Face_02068574 *f, u16 a, u16 b);
void Mtx43_TransformPoint2D(Pt_02068574 *in, Mtx_02068574 *m, Pt_02068574 *out);
void UiDevice_DrawQuad(Vtx_02068574 *v, s32 alpha, s32 n, void *tex, s32 f, u16 *cnt);
void UiRenderer_DrawText(Font_02068574 *font, const Style_02068574 *style, Ctx_02068574 *ctx, Src_02068574 *src, s32 a4, s32 a5, u16 *cnt);
}

/* packed 4.12 -> 12.4 texture coordinate pair */
#define TC(s, t) ((u16)(s16)((s) >> 8) | ((u16)(s16)((t) >> 8) << 16))
#pragma always_inline on
static inline fx32 FxMul_02068574(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void SetX_02068574(Pt_02068574 *v, s32 l, s32 r) { v[0].x = l; v[3].x = l; v[1].x = r; v[2].x = r; }
static inline void SetY_02068574(Pt_02068574 *v, s32 t, s32 b) { v[0].y = t; v[1].y = t; v[2].y = b; v[3].y = b; }
void UiRenderer_DrawText(Font_02068574 *font, const Style_02068574 *style, Ctx_02068574 *ctx, Src_02068574 *src, s32 a4, s32 a5, u16 *cnt)
{
    Mtx_02068574 mtx;
    Pt_02068574 v[4];
    u32 tc[4];
    Vtx_02068574 vtx[4];
    u16 *text;
    Pt_02068574 lo;
    Pt_02068574 hi;
    s32 g;
    s32 b;
    s32 r;
    u16 color;
    s32 vofs;
    s32 y;
    s32 lastKey;
    void *tex;
    u32 n;
    u32 i;
    fx32 xs;
    bool out;
    int j;
    s32 alpha;
    BOOL xlate;
    Face_02068574 *face;
    u16 *p;
    fx32 scale;
    fx32 x;
    const Glyph_02068574 *gl;

    UiDevice_BeginObject(ctx->f38);
    *cnt = 0;
    r = font->r;
    g = font->g;
    b = font->b;
    if (style) {
        if (style->r != 0xff)
            r = UiRenderer_MulColorTo5Bit(r, style->r);
        else
            r = r * 31 / 255;
        if (style->g != 0xff)
            g = UiRenderer_MulColorTo5Bit(font->g, style->g);
        else
            g = g * 31 / 255;
        if (style->r != 0xff)
            b = UiRenderer_MulColorTo5Bit(font->b, style->b);
        else
            b = b * 31 / 255;
        color = (u16)(r | (g << 5) | (b << 10));
        if (style->a != 0xff)
            alpha = UiRenderer_MulColorTo5Bit(font->a, style->a);
        else
            alpha = font->a * 31 / 255;
    } else {
        color = (u16)((r * 31 / 255) | ((g * 31 / 255) << 5) | ((b * 31 / 255) << 10));
        alpha = font->a * 31 / 255;
    }
    if (alpha == 0)
        return;

    UiRenderer_BuildMatrix(&mtx, font, ctx->f3c, ctx->f40);
    mtx.m[0] = FX_Mul_UiText(mtx.m[0], font->f14);
    mtx.m[1] = FX_Mul_UiText(mtx.m[1], font->f14);
    mtx.m[3] = FX_Mul_UiText(mtx.m[3], font->f18);
    mtx.m[4] = FX_Mul_UiText(mtx.m[4], font->f18);
    if (style) {
        if (UiRenderer_IsTranslationOnly(&style->mtx)) {
            mtx.m[9] += style->mtx.m[9];
            mtx.m[10] += style->mtx.m[10];
        } else {
            Mtx43_Concat(&mtx, &mtx, &style->mtx);
        }
    }
    if (UiRenderer_IsTranslationOnly(&mtx))
        xlate = TRUE;
    else
        xlate = FALSE;
    face = ctx->face;
    if (xlate && mtx.m[9] > 0x100000)
        return;

    text = 0;
    {
        u16 *buf = sDrawTextUtf8;
        u16 *dst;
        memset(buf, 0, 0x400);
        dst = sDrawTextUtf16;
        memset(dst, 0, 0x800);
        if (src) {
            text = buf;
            src->Get(&text);
            Text_Utf8ToUtf16(dst, text);
        } else {
            Text_Utf8ToUtf16(dst, ctx->str);
        }
    }
    {
        s32 w = ctx->f40;
        vofs = 0x800;
        if (mtx.m[1] > 0x800)
            vofs -= 0x1000;
        y = -(w * 0xc0) >> 12;
    }
    p = sDrawTextUtf16;
    if (face != 0 && p != 0) {
        if (*p == 0)
            return;
        if (ctx->f2a) {
            UiRenderer_GetClipRect(ctx->f24, &lo, &hi);
            UiFontList_WrapText(gUiFonts, face, p, p, hi.x - lo.x, mtx.m[0]);
        }
        scale = 0x1000;
        if (ctx->f2b) {
            s32 lim = ctx->f2c << 8;
            s32 w = UiFontList_GetTextWidth(gUiFonts, face, p) << 12;
            if (w != 0 && w >= lim)
                scale = FX_Div(lim, w);
        }
        lastKey = -1;
        tex = 0;
        while (*p != 0) {
            n = UiRenderer_GetLineLength(p);
            x = (-ctx->f3c << 8) >> 12;
            switch (ctx->align) {
            case 1:
                x -= FxMul_02068574(scale, UiFontList_GetLineWidth(gUiFonts, face, p)) / 2;
                break;
            case 2:
                x -= FxMul_02068574(scale, UiFontList_GetLineWidth(gUiFonts, face, p));
                break;
            }
            for (i = 0; i < n; p++, i++) {
                gl = UiFontList_GetGlyph(gUiFonts, face, *p);
                if (gl == 0)
                    continue;
                if (gl->f14 != 0) {
                    if (gl->key != lastKey) {
                        tex = UiTextureList_FindTexture(gUiTextures, gl->key);
                        lastKey = gl->key;
                    }
                    if (tex == 0)
                        return;
                    xs = x;
                    if (i != 0) {
                        s32 k = UiFontList_GetKerning(gUiFonts, face, p[-1], p[0]);
                        xs = x + FxMul_02068574(k, scale);
                        x += k;
                    }
                    {
                        s32 right;
                        s32 ww;
                        s32 top;
                        s32 hh;
                        s32 left;
                        left = xs + FxMul_02068574(gl->ox, scale);
                        left <<= 12;
                        hh = gl->h << 12;
                        top = ((-gl->oy << 12) + (y << 12));
                        ww = gl->w;
                        right = FxMul_02068574(ww << 12, scale) + left;
                        out = FALSE;
                        SetY_02068574(v, top, (top + hh));
                        SetX_02068574(v, left, right);
                    }
                    if (xlate) {
                        v[0].x += mtx.m[9];
                        v[0].y += mtx.m[10];
                        v[1].x += mtx.m[9];
                        v[1].y += mtx.m[10];
                        v[2].x += mtx.m[9];
                        v[2].y += mtx.m[10];
                        v[3].x += mtx.m[9];
                        v[3].y += mtx.m[10];
                        if (v[0].x >= 0xff000 || v[1].x < 0 || v[0].y >= 0x17f000 || v[2].y < 0)
                            out = TRUE;
                    } else {
                        for (j = 0; j < 4; j++)
                            Mtx43_TransformPoint2D(&v[j], &mtx, &v[j]);
                    }
                    if (!out) {
                        u32 k;
                        tc[0] = TC((gl->u << 12) + 0x800, vofs + (gl->v << 12));
                        tc[1] = TC(((gl->u + gl->w) << 12) + 0x800, vofs + (gl->v << 12));
                        tc[2] = TC(((gl->u + gl->w) << 12) + 0x800, vofs + ((gl->v + gl->h) << 12));
                        tc[3] = TC((gl->u << 12) + 0x800, vofs + ((gl->v + gl->h) << 12));
                        for (k = 0; k < 4; k++) {
                            vtx[k].x = (v[k].x + 0x800) >> 8;
                            vtx[k].y = (v[k].y + 0x800) >> 8;
                            vtx[k].z = sUiRenderState.f4;
                            vtx[k].uv = tc[k];
                            vtx[k].color = color;
                        }
                        if (a5 && *cnt + 0x1c > 0xa8) {
                            *cnt = 0;
                            a5 = 0;
                        }
                        UiDevice_DrawQuad(vtx, alpha, 1, tex, a5, cnt);
                    }
                }
                x += FxMul_02068574(gl->adv, scale);
            }
            if (*p != 0)
                p++;
            y += face->lineH;
        }
    }
    gUiDevice_polygonId = (gUiDevice_polygonId + 1) & 0x3f;
}
