#include <nitro/types.h>

#pragma thumb on

typedef struct UnkCanvas_020c4ec4 {
    u8 *buf;
    s32 w;
    s32 h;
    u8 bpp;
    u8 pad[3];
    u32 shifts; /* bits 0-7: log2 tile block width, bits 8-15: height */
} UnkCanvas_020c4ec4;

typedef struct {
    s32 w;
    s32 h;
    s32 sw;
    s32 sh;
} UnkGeo_020c4ec4;

u32 func_020c4738(u32 x, u32 y, s32 w, s32 h, s32 sw, s32 sh);
void func_020c4834(u8 *dst, s32 x, s32 y, s32 w, s32 h, u32 c, int bpp);

static inline void Set(u32 *o, s32 v) {
    *o = v;
}

static inline u32 TileIdx(const UnkGeo_020c4ec4 *g, u32 tx, u32 ty) {
    return func_020c4738(tx, ty, g->w, g->h, g->sw, g->sh);
}

/* Fill a pixel rectangle with colour c, one 8x8 character at a time. */
void func_020c4ec4(const UnkCanvas_020c4ec4 *cv, u32 c, s32 x, s32 y, s32 w, s32 h) {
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
    bpp = cv->bpp;
    if (bpp == 4) {
        c = c | (c << 4);
        c = c | (c << 8);
        c = c | (c << 16);
    } else {
        c = c | (c << 8);
        c = c | (c << 16);
    }
    shifts = cv->shifts;
    tx0 = x & ~7;
    ty = y & ~7;
    tx1 = (x2 + 7) & ~7;
    ty1 = (y2 + 7) & ~7;
    g.w = cv->w;
    g.h = cv->h;
    g.sw = shifts << 24 >> 24;
    g.sh = shifts << 16 >> 24;
    tile = bpp * 64 / 8;
    tcx0 = tx0 / 8;
    buf = cv->buf;
    tcy = ty / 8;
    for (; ty < ty1; tcy++, ty += 8) {
        if (ty < y) {
            oy = y - ty;
        } else {
            oy = 0;
        }
        hh = ((y2 - ty > 8) ? 8 : y2 - ty) - oy;
        for (tx = tx0, tcx = tcx0; tx < tx1; tx += 8, tcx++) {
            idx = TileIdx(&g, tcx, tcy);
            ox = (tx < x) ? x - tx : 0;
            Set((u32 *)&d, x2 - tx);
            if (d > 8) {
                d = 8;
            }
            ww = d - ox;
            func_020c4834(buf + idx * tile, ox, oy, ww, hh, c, bpp);
        }
    }
}

#pragma thumb reset
