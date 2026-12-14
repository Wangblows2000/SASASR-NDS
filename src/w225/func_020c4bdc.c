#include <nitro/types.h>

#pragma thumb on

typedef struct UnkCanvas_020c4bdc {
    u8 *buf;
    s32 w;
    s32 h;
    u8 bpp;
    u8 pad[3];
    union { struct { u32 sw : 8; u32 sh : 8; } b; u32 word; } u;
} UnkCanvas_020c4bdc;

typedef struct {
    u8 cellWidth;
    u8 cellHeight;
    u8 pad2[4];
    u8 bpp;
} UnkGlyphInfo_020c4bdc;

typedef struct {
    u8 pad0[8];
    UnkGlyphInfo_020c4bdc *info;
} UnkFontRes_020c4bdc;

typedef struct {
    UnkFontRes_020c4bdc *res;
} UnkFont_020c4bdc;

typedef struct {
    u8 left;
    u8 glyphWidth;
} UnkWidths_020c4bdc;

typedef struct {
    UnkWidths_020c4bdc *widths;
    u8 *bits;
} UnkGlyph_020c4bdc;

typedef struct {
    u8 *dst;
    u8 *src;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 pitch;
    s32 bpp;
    u32 dstBpp;
    s32 colorOff;
} UnkDraw_020c4bdc;

u32 func_020c4738(u32 x, u32 y, s32 w, s32 h, s32 sw, s32 sh);
void func_020c4900(const UnkDraw_020c4bdc *p);

typedef struct {
    s32 w;
    s32 h;
    s32 sw;
    s32 sh;
} UnkGeo_020c4bdc;

static inline u32 TileIdx(const UnkGeo_020c4bdc *g, u32 tx, u32 ty) {
    return func_020c4738(tx, ty, g->w, g->h, g->sw, g->sh);
}

static inline void Sub8(u32 *o, s32 v, s32 n) { *o = v - n * 8; }

void func_020c4bdc(const UnkCanvas_020c4bdc *cv, const UnkFont_020c4bdc *font, s32 x, s32 y, s32 color, const UnkGlyph_020c4bdc *glyph) {
    UnkDraw_020c4bdc d;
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
    gw = glyph->widths->glyphWidth;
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
    d.src = glyph->bits;
    d.h = gh;
    d.w = gw;
    d.colorOff = color - 1;
    d.bpp = font->res->info->bpp;
    d.dstBpp = cv->bpp;
    d.pitch = d.bpp * font->res->info->cellWidth;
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
            d.dst = buf + idx * tile;
            func_020c4900(&d);
        }
    }
}

#pragma thumb reset
