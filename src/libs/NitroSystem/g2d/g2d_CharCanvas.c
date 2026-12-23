#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_CharCanvas.h"
#include "libs/NitroSDK/math/clz.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/g2d/g2d_Font.h"
#include "libs/NitroSystem/g2d/g2di_BitReader.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkGeo_020c4bdc UnkGeo_020c4bdc;
typedef struct UnkGeo_020c4ec4 UnkGeo_020c4ec4;
typedef struct UnkShape_020c50e4 UnkShape_020c50e4;

struct UnkGeo_020c4ec4 {
    s32 w;
    s32 h;
    s32 sw;
    s32 sh;
};

struct UnkGeo_020c4bdc {
    s32 w;
    s32 h;
    s32 sw;
    s32 sh;
};

struct UnkShape_020c50e4 {
    u32 shape : 8;
    u32 size : 8;
    u32 pad : 16;
};

#pragma thumb on
void *OBJSizeToShape(u8 *p) {
    return shape_g2d_CharCanvas[p[1]][p[0]];
}

void ClearChar(u32 *buf, s32 x, s32 y, s32 w, s32 h, u32 value, s32 bpp)
{
    if (w == 8 && h == 8) {
        MIi_CpuClearFast(value, buf, bpp << 3);
        return;
    }
    if (bpp == 4) {
        u32 xs = x << 2;
        u32 rs = 32 - (xs + (w << 2));
        u32 mask = ((0xffffffff >> xs) << (xs + rs)) >> rs;
        u32 v;
        u32 *p;
        u32 inv;
        u32 *end;
        v = value & mask;
        inv = ~mask;
        p = buf + y;
        end = p + h;
        while (p < end) {
            *p = (*p & inv) | v;
            p++;
        }
    } else {
        u32 xs = x << 3;
        u32 rs = 64 - (xs + (w << 3));
        u32 t = 0xffffffff >> xs;
        u32 lo;
        u32 hi;
        u32 vlo;
        u32 vhi;
        u32 ilo;
        u32 ihi;
        u32 *end;
        if (rs >= 32) {
            lo = (t << (xs + (rs - 32))) >> (rs - 32);
        } else {
            lo = t << xs;
        }
        hi = 0xffffffff << rs;
        if (xs >= 32) {
            xs -= 32;
            hi = (hi >> (xs + rs)) << xs;
        } else {
            hi = hi >> rs;
        }
        vlo = value & lo;
        vhi = value & hi;
        ilo = ~lo;
        ihi = ~hi;
        buf += y * 2;
        end = buf + h * 2;
        while (buf < end) {
            buf[0] = (buf[0] & ilo) | vlo;
            buf[1] = (buf[1] & ihi) | vhi;
            buf += 2;
        }
    }
}
#pragma thumb reset

#pragma optimization_level 2
#pragma thumb on
void LetterChar(const LetterCharParam *p)
{
    u32 x0;
    s32 y0;
    s32 y1;
    u32 dstBpp;
    u32 i;
    u32 x1;
    s32 sx;
    s32 sy;
    u8 *src;
    s32 bitPos;
    s32 pitch;
    s32 bpp;

    x0 = p->x >= 0 ? p->x : 0;
    y0 = p->y;
    if (y0 < 0) y0 = 0;
    x1 = p->x + p->width;
    if ((s32)x1 >= 8) x1 = 8;
    y1 = p->y + p->height;
    if (y1 >= 8) y1 = 8;
    sy = -(p->y > 0 ? 0 : p->y);
    sx = -(p->x > 0 ? 0 : p->x);
    pitch = p->srcPitch;
    bpp = p->srcBpp;
    bitPos = sy * pitch + bpp * sx;
    src = (u8 *)p->src;
    dstBpp = p->dstBpp;

    x0 *= dstBpp;
    x1 *= dstBpp;

    if (dstBpp == 4) {
        NNSiG2dBitReader r;
        u32 *row = p->dst + y0;
        u32 *end = p->dst + y1;
        s32 off = p->colorOffset;
        if (row < end) do {
            u32 v = *row;
            r.numRestBits = 0;
            r.pSrc = src + ((u32)bitPos >> 3);
            r.current = 0;
            NNSi_G2dBitReaderRead(&r, bitPos % 8);
            i = x0;
            if (i < (u32)x1) {
                do {
                    u32 c = NNSi_G2dBitReaderRead(&r, bpp);
                    if (c) {
                        v = (v & ~(0xf << i)) | ((off + c) << i);
                    }
                    i += 4;
                } while (i < x1);
            }
            *row = v;
            bitPos += pitch;
            row++;
        } while (row < end);
    } else {
        NNSiG2dBitReader r;
        u32 *row = p->dst + y0 * 2;
        u32 *end = p->dst + y1 * 2;
        s32 off = p->colorOffset;
        if (row < end) do {
            u32 lo = row[0];
            u32 hi = row[1];
            r.numRestBits = 0;
            r.pSrc = src + ((u32)bitPos >> 3);
            r.current = 0;
            NNSi_G2dBitReaderRead(&r, bitPos % 8);
            i = x0;
            if (i < (u32)x1) do {
                u32 c = NNSi_G2dBitReaderRead(&r, bpp);
                if (c) {
                    if (i < 32) {
                        lo = (lo & ~(0xff << i)) | ((off + c) << i);
                    } else {
                        u32 sh = i - 32;
                        hi = (hi & ~(0xff << sh)) | ((off + c) << sh);
                    }
                }
                i += 8;
            } while (i < x1);
            row[0] = lo;
            row[1] = hi;
            bitPos += pitch;
            row += 2;
        } while (row < end);
    }
}
#pragma thumb reset

#pragma opt_propagation off

#pragma thumb on
void DrawGlyphLine(const UnkCanvas_020c4ab0 *cv, const UnkFont_020c4ab0 *f, s32 x, s32 y, s32 color, const NNSG2dGlyph *g)
{
    s32 yEnd;
    u32 cy0;
    LetterCharParam ctx;
    s32 nx;
    u32 cx1;
    s32 skip;
    u8 *base;
    u32 cy1;
    s32 w;
    s32 xEnd;
    u32 cw;
    s32 y1;
    s32 h;
    s32 px;
    s32 x1;
    u32 ch;
    s32 charSize;
    u8 *dst;
    s32 ny;
    u32 cx0;

    charSize = (cv->bpp * 64) / 8;
    cw = cv->cw;
    ch = cv->ch;
    base = cv->base;
    w = g->pWidths->glyphWidth;
    h = f->res->info->cellHeight;
    if (w == 0) {
        return;
    }
    x1 = x + w;
    if (x1 < 0) {
        return;
    }
    y1 = y + h;
    if (y1 < 0) {
        return;
    }
    cx0 = x <= 0 ? 0 : (u32)x >> 3;
    cy0 = y <= 0 ? 0 : (u32)y >> 3;
    cx1 = (u32)(x1 + 7) >> 3;
    if (cx1 >= cw) {
        cx1 = cw;
    }
    cy1 = (u32)(y1 + 7) >> 3;
    if (cy1 >= ch) {
        cy1 = ch;
    }
    nx = cx1 - cx0;
    ny = cy1 - cy0;
    if (nx < 0 || ny < 0) {
        return;
    }
    dst = base + charSize * (cx0 + cv->stride * cy0);
    skip = (cv->stride - nx) * charSize;
    if (x >= 0) {
        x &= 7;
    }
    if (y >= 0) {
        y &= 7;
    }
    xEnd = x - nx * 8;
    yEnd = y - ny * 8;
    ctx.src = g->image;
    ctx.width = w;
    ctx.height = h;
    ctx.colorOffset = color - 1;
    ctx.srcBpp = f->res->info->bpp;
    ctx.dstBpp = cv->bpp;
    ctx.srcPitch = ctx.srcBpp * f->res->info->cellWidth;
    if (y > yEnd) {
        do {
            ctx.y = y;
            px = x;
            if (px > xEnd) {
                do {
                    ctx.dst = (u32 *)dst;
                    ctx.x = px;
                    LetterChar(&ctx);
                    px -= 8;
                    dst += charSize;
                } while (px > xEnd);
            }
            dst += skip;
            y -= 8;
        } while (y > yEnd);
    }
}
#pragma thumb reset
#pragma optimization_level reset
#pragma opt_propagation reset

#pragma thumb on

static inline u32 TileIdx(const UnkGeo_020c4bdc *g, u32 tx, u32 ty) {
    return GetCharIndex1D(tx, ty, g->w, g->h, g->sw, g->sh);
}

static inline void Sub8(u32 *o, s32 v, s32 n) { *o = v - n * 8; }

void DrawGlyph1D(const UnkCanvas_020c4bdc *cv, const UnkFont_020c4bdc *font, s32 x, s32 y, s32 color, const NNSG2dGlyph *glyph) {
    LetterCharParam d;
    s32 xe;
    s32 ye;
    u8 *buf;
    UnkGeo_020c4bdc g;
    s32 tile;
    u32 tx0;
    u32 ty0;
    s32 lx;
    s32 gh;
    u32 tx;
    s32 nx;
    u32 ty1;
    s32 ny;
    s32 y2;
    s32 ch;
    s32 x2;
    s32 gw;
    s32 cw;
    u32 tx1;
    tile = (cv->bpp << 6) / 8;
    cw = cv->w;
    ch = cv->h;
    gw = glyph->pWidths->glyphWidth;
    gh = font->res->info->cellHeight;
    if (gw == 0) return;
    x2 = x + gw;
    if (x2 < 0) return;
    y2 = y + gh;
    if (y2 < 0) return;
    tx0 = (x <= 0) ? 0 : (u32)x >> 3;
    ty0 = 0;
    if (y > 0) ty0 = (u32)y >> 3;
    tx1 = (u32)(x2 + 7) >> 3;
    if (tx1 >= cw) tx1 = cw;
    ty1 = (u32)(y2 + 7) >> 3;
    if (ty1 >= ch) ty1 = ch;
    nx = tx1 - tx0;
    ny = ty1 - ty0;
    if (nx < 0 || ny < 0) return;
    if (x >= 0) x &= 7;
    if (y >= 0) y &= 7;
    Sub8((u32 *)&xe, x, nx);
    ye = y - ny * 8;
    buf = cv->buf;
    d.src = glyph->image;
    d.height = gh;
    d.width = gw;
    d.colorOffset = color - 1;
    d.srcBpp = font->res->info->bpp;
    d.dstBpp = cv->bpp;
    d.srcPitch = d.srcBpp * font->res->info->cellWidth;
    {
        s32 w = cv->w;
        u32 word = cv->u.word;
        g.w = w;
        g.h = cv->h;
        g.sw = word << 24 >> 24;
        g.sh = word << 16 >> 24;
    }
    for (; y > ye; ty0++, y -= 8) {
        d.y = y;
        for (lx = x, tx = tx0; lx > xe; lx -= 8, tx++) {
            u32 idx = TileIdx(&g, tx, ty0);
            d.x = lx;
            d.dst = (u32 *)(buf + idx * tile);
            LetterChar(&d);
        }
    }
}

void ClearContinuous(const NNSG2dCharCanvas *cv, u32 c) {
    if (cv->dstBpp == 4) { c = c | (c << 4); c = c | (c << 8); c = c | (c << 16); } else { c = c | (c << 8); c = c | (c << 16); }
MIi_CpuClearFast(c, cv->charBase, cv->areaWidth * cv->areaHeight * ((s32)(cv->dstBpp * 8 * 8) / 8));
}

void ClearLine(const NNSG2dCharCanvas *cv, u32 c) {
    s32 i;
    u8 *dst;
    s32 tile;
    u32 len;
    s32 stride;
    if (cv->dstBpp == 4) {
        c = c | (c << 4);
        c = c | (c << 8);
        c = c | (c << 16);
    } else {
        c = c | (c << 8);
        c = c | (c << 16);
    }
    tile = (cv->dstBpp << 6) / 8;
    stride = tile * cv->param;
    len = tile * cv->areaWidth;
    dst = cv->charBase;
    for (i = 0; i < cv->areaHeight; i++) {
        MIi_CpuClearFast(c, dst, len);
        dst += stride;
    }
}

void ClearAreaLine(const NNSG2dCharCanvas *canvas, u32 color, s32 x, s32 y, s32 w, s32 h)
{
    s32 cy;
    s32 th;
    s32 right;
    s32 bottom;
    s32 cx1;
    s32 cy1;
    u8 *row;
    s32 cx0;
    s32 charSize;
    s32 lineSize;
    u8 bpp;
    s32 ty0;
    s32 cx;
    u8 *p;
    s32 tx0;
    s32 tx1;

    right = x + w;
    bottom = y + h;
    bpp = canvas->dstBpp;
    if (bpp == 4) {
        color = color | (color << 4);
        color = color | (color << 8);
        color = color | (color << 16);
    } else {
        color = color | (color << 8);
        color = color | (color << 16);
    }
    cx0 = x & ~7;
    cy = y & ~7;
    cx1 = (right + 7) & ~7;
    cy1 = (bottom + 7) & ~7;
    charSize = bpp * 64 / 8;
    lineSize = canvas->param * charSize;
    row = canvas->charBase + charSize * (cx0 / 8 + (cy / 8) * canvas->param);

    for (; cy < cy1; row += lineSize, cy += 8) {
        ty0 = cy < y ? y - cy : 0;
        th = ((bottom - cy > 8) ? 8 : bottom - cy) - ty0;
        for (cx = cx0, p = row; cx < cx1; cx += 8, p += charSize) {
            tx0 = (cx < x) ? x - cx : 0;
            tx1 = right - cx;
            if (tx1 > 8) {
                tx1 = 8;
            }
            ClearChar((u32 *)p, tx0, ty0, tx1 - tx0, th, color, bpp);
        }
    }
}

static inline void Set(u32 *o, s32 v) {
    *o = v;
}

static inline u32 TileIdx_ClearArea1D(const UnkGeo_020c4ec4 *g, u32 tx, u32 ty) {
    return GetCharIndex1D(tx, ty, g->w, g->h, g->sw, g->sh);
}

/* Fill a pixel rectangle with colour c, one 8x8 character at a time. */
void ClearArea1D(const NNSG2dCharCanvas *cv, u32 c, s32 x, s32 y, s32 w, s32 h) {
    s32 d;
    s32 ty;
    s32 hh;
    s32 x2;
    s32 y2;
    s32 tx1;
    s32 ty1;
    u8 *buf;
    s32 tcx0;
    s32 tx0;
    UnkGeo_020c4ec4 g;
    s32 tile;
    s32 tcy;
    u8 bpp; /* u8 local + int parameter: spill slot below tile/tcy */
    s32 oy;
    s32 tx;
    s32 tcx;
    s32 ox;
    s32 ww;
    u32 idx;
    u32 shifts;

    x2 = x + w;
    y2 = y + h;
    bpp = cv->dstBpp;
    if (bpp == 4) {
        c = c | (c << 4);
        c = c | (c << 8);
        c = c | (c << 16);
    } else {
        c = c | (c << 8);
        c = c | (c << 16);
    }
    shifts = cv->param;
    tx0 = x & ~7;
    ty = y & ~7;
    tx1 = (x2 + 7) & ~7;
    ty1 = (y2 + 7) & ~7;
    g.w = cv->areaWidth;
    g.h = cv->areaHeight;
    g.sw = shifts << 24 >> 24;
    g.sh = shifts << 16 >> 24;
    tile = bpp * 64 / 8;
    tcx0 = tx0 / 8;
    buf = cv->charBase;
    tcy = ty / 8;
    for (; ty < ty1; tcy++, ty += 8) {
        if (ty < y) {
            oy = y - ty;
        } else {
            oy = 0;
        }
        hh = ((y2 - ty > 8) ? 8 : y2 - ty) - oy;
        for (tx = tx0, tcx = tcx0; tx < tx1; tx += 8, tcx++) {
            idx = TileIdx_ClearArea1D(&g, tcx, tcy);
            ox = (tx < x) ? x - tx : 0;
            Set((u32 *)&d, x2 - tx);
            if (d > 8) {
                d = 8;
            }
            ww = d - ox;
            ((void (*)(u8 *, s32, s32, s32, s32, u32, int))ClearChar)(buf + idx * tile, ox, oy, ww, hh, c, bpp);
        }
    }
}

void InitCharCanvas(NNSG2dCharCanvas *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    p->areaWidth = b;
    p->areaHeight = c;
    p->dstBpp = d;
    p->charBase = (u8 *)a;
    p->vtable = (const NNSiG2dCharCanvasVTable *)e;
    p->param = f;
}

#define GLYPH(f) ((NNSG2dFontGlyph *)(f)->res->unk8)

s32 NNS_G2dCharCanvasDrawChar(UnkCanvas_020c5014 *cv, const W43Font *f, s32 x, s32 y, u32 color, u16 c) {
    NNSG2dGlyph ci;
    u32 idx = NNS_G2dFontFindGlyphIndex((const NNSG2dFont *)f, c);
    if (idx == 0xffff) {
        idx = f->res->altChar;
    }
    ci.pWidths = ((const NNSG2dCharWidths * (*)(const W43Font *, u32))NNS_G2dFontGetCharWidthsFromIndex)(f, idx);
    ci.image = GLYPH(f)->glyphTable + idx * GLYPH(f)->cellSize;
    switch (GLYPH(f)->flags) {
    case 0:
    case 7:
        x += ci.pWidths->left;
        break;
    case 1:
    case 2:
        x -= GLYPH(f)->cellWidth;
        y += ci.pWidths->left;
        break;
    case 3:
    case 4:
        x -= ci.pWidths->left + ci.pWidths->glyphWidth;
        y -= GLYPH(f)->cellHeight;
        break;
    case 5:
    case 6:
        y -= ci.pWidths->left + GLYPH(f)->cellHeight;
        break;
    }
    cv->ops->pDrawGlyph((const struct NNSG2dCharCanvas *)cv, (const NNSG2dFont *)f, x, y, color, &ci);
    return ci.pWidths->charWidth;
}

void NNS_G2dCharCanvasInitForBG(void *p, s32 a, s32 b, s32 c, s32 d) {
    InitCharCanvas(p, a, b, c, d, (s32)kVTableBG_g2d_CharCanvas, b);
}

void NNS_G2dCharCanvasInitForOBJ1D(void *dst, u32 p1, s32 w, s32 h, u32 p4) {
    UnkShape_020c50e4 s;
    s32 sw;
    s32 sh;
    const u8 *ent;
    if (w >= 8) {
        sw = 3;
    } else {
        sw = 31 - MATH_CountLeadingZerosFunc(w);
    }
    if (h >= 8) {
        sh = 3;
    } else {
        sh = 31 - MATH_CountLeadingZerosFunc(h);
    }
    ent = &objs_g2d_CharCanvas[sh][sw * 2];
    s.shape = ent[0];
    s.size = ent[1];
    ((void (*)(void *, u32, s32, s32, u32, void *, UnkShape_020c50e4))InitCharCanvas)(dst, p1, w, h, p4, kVTableOBJ1D_g2d_CharCanvas, s);
}

void NNS_G2dMapScrToCharText(u16 *scr, s32 w, s32 h, s32 x, s32 y, s32 scrW, u32 chr, u32 pal) {
    if (scrW <= 32) {
        NNS_G2dMapScrToChar256x16Pltt(scr + (x + scrW * y), w, h, scrW, chr, pal);
    } else {
        s32 xEnd = x + w;
        s32 yEnd = y + h;
        u32 palBits = (pal << 28) >> 16;
        for (; y < yEnd; y++) {
            s32 i;
            u16 *row = scr + (y >= 32 ? y + 32 : y) * 32;
            for (i = x; i < xEnd; i++) {
                s32 tx = i;
                if (i >= 32) {
                    tx = i + 0x3e0;
                }
                row[tx] = palBits | chr++;
            }
        }
    }
}

void NNS_G2dMapScrToChar256x16Pltt(u16 *dst, s32 w, s32 h, s32 stride, u32 chr, u32 pal) {
    u16 palBits = pal << 12;
    s32 y;
    for (y = 0; y < h; y++) {
        u16 *p = dst;
        s32 x;
        for (x = 0; x < w; x++) {
            *p++ = (u16)(palBits | chr++);
        }
        dst += stride;
    }
}

u32 NNSi_G2dCalcRequiredOBJ(u32 a, u32 b) {
    u32 ah = a >> 3;
    u32 bh = b >> 3;
    u32 a4 = (a & 4) >> 2;
    u32 b4 = (b & 4) >> 2;
    u32 ax = ((a & 2) >> 1) + (a & 1);
    u32 bx = ((b & 2) >> 1) + (b & 1);
    u32 n = 0;
    n += ah * bh;
    n += bh * (a4 + ax * 2);
    n += ah * (b4 + bx * 2);
    n += (ax + a4) * (bx + b4);
    return n;
}

static inline void Pos_020c5278(GXOamAttr *oam, int px, int py) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)py | (((u32)px & 0x1ff) << 16);
}

int NNS_G2dArrangeOBJ1D(GXOamAttr *oam, int w, int h, int x, int y, int mode, int name, int shift) {
    int sw;
    int sh;
    const u8 *ent;
    int bw;
    int bh;
    u32 restW;
    u32 restH;
    int count;
    int j;
    int nx;
    int ny;
    int step;
    int i;
    int py;
    u32 shapeAttr;
    int cs;
    int n;

    if (w >= 8) {
        sw = 3;
    } else {
        sw = 31 - MATH_CountLeadingZerosFunc(w);
    }
    if (h >= 8) {
        sh = 3;
    } else {
        sh = 31 - MATH_CountLeadingZerosFunc(h);
    }
    ent = &objs_g2d_CharCanvas[sh][sw * 2];
    bw = ent[0];
    bh = ent[1];
    restW = w & (~0u << bw);
    restH = h & (~0u << bh);
    cs = (mode == 0) ? 1 : 2;
    count = 0;
    shapeAttr = (u32)OBJSizeToShape(ent);
    nx = w >> bw;
    ny = h >> bh;
    step = ((cs << bw) << bh) >> shift;
    for (i = 0; i < ny; i++) {
        py = y + ((i << bh) << 3);
        for (j = 0; j < nx; j++) {
            u32 a;
            Pos_020c5278(oam, x + ((j << bw) << 3), py);
            a = (oam->attr01 & 0x3fff3fff) | shapeAttr;
            oam->attr2 = (oam->attr2 & ~0x3ff) | name;
            oam->attr01 = (a & 0xffffdfff) | (mode << 13);
            oam++;
            name += step;
        }
    }
    count += nx * ny;
    if (restW < w) {
        u32 rw = w - restW;
        n = NNS_G2dArrangeOBJ1D(oam, rw, restH, x + restW * 8, y, mode, name, shift);
        oam += n;
        count += n;
        name += (cs * rw * restH) >> shift;
    }
    if (restH < h) {
        u32 rh = h - restH;
        n = NNS_G2dArrangeOBJ1D(oam, restW, rh, x, y + restH * 8, mode, name, shift);
        oam += n;
        count += n;
        name += (rh * (cs * restW)) >> shift;
    }
    if (restW < w && restH < h) {
        count += NNS_G2dArrangeOBJ1D(oam, w - restW, h - restH, x + restW * 8, y + restH * 8, mode, name, shift);
    }
    return count;
}

#pragma thumb reset

