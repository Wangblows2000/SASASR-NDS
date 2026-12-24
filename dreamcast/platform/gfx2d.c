/* The 2D side of the two former display engines, drawn as textured quads.
 *
 * Once per frame gfx2d_draw reads the display registers (dc_reg), the sprite tables and the
 * layout for the current part of the game (gfx2d_layout.c). A background is one texture for the
 * whole layer, a sprite is one texture per tile block and palette. Both stay in texture memory and
 * are built again only when the change stamps of the memory they were made from have moved.
 *
 * Quads go to the translucent list from back to front, above DC_Z_2D. Layers of the main engine
 * with a lower priority than the 3D picture (BG0) go to the punch-through list at a depth behind
 * all 3D polygons.
 *
 * Not supported, because nothing in the game uses it: mosaic, the sprite-shaped window and the
 * single large bitmap of graphics mode 6. */
#include "dc_platform.h"
#include "dc_vram.h"
#include "gfx3d.h"
#include "hires.h"
#include <dc/sq.h>
#include <string.h>

#define REG16(e, a) (*(vu16 *)&dc_reg[(e) * 0x1000 + (a)])
#define REG32(e, a) (*(vu32 *)&dc_reg[(e) * 0x1000 + (a)])
#define ARRAY_COUNT(a) ((int)(sizeof(a) / sizeof(a)[0]))

#define SCREEN_W 256
#define SCREEN_H 192
#define DEPTH_BEHIND 2e-7f          /* farther than any 3D polygon, nearer than the background plane */
#define TR_BUDGET (76 * 1024)       /* vertex bytes that video.c keeps free for the 2D layers */
#define PT_BUDGET (28 * 1024)
#define IDLE_FRAMES 2               /* after this many frames and dc_wait_render the PVR has finished with a texture */

static u32 sFrame = IDLE_FRAMES;

/* --- texture building ----------------------------------------------------------------------------- */

/* Text, tiles and maps are decoded to lines of ARGB1555 pixels, then stored in the PVR's twiddled
 * order. In that order the 64 pixels of an 8x8 tile are consecutive. */

#define OPAQUE 0x8000
#define MAX_TEX 512

static u8 sTwidX[64], sTwidY[64];   /* position of the k-th pixel of a twiddled tile */

static inline u16 to_1555(u32 c) { return (c & 0x1f) << 10 | (c & 0x3e0) | (c >> 10 & 0x1f); }

static u32 spread(u32 v) {
    u32 r = 0;
    for (int i = 0; i < 8; i++) r |= (v >> i & 1) << (i * 2);
    return r;
}

/* Gives transparent pixels the colour of a neighbour, so that filtering does not darken edges. */
static void fill_edges(const u16 *up, u16 *line, const u16 *down, int w) {
    for (int x = 0; x < w; x++) {
        if (line[x] & OPAQUE) continue;
        u16 c = 0;
        if (x > 0 && line[x - 1] & OPAQUE) c = line[x - 1];
        else if (x + 1 < w && line[x + 1] & OPAQUE) c = line[x + 1];
        else if (up && up[x] & OPAQUE) c = up[x];
        else if (down && down[x] & OPAQUE) c = down[x];
        line[x] = c & ~OPAQUE;
    }
}

/* Stores row ty of tiles of a w x h texture. px: 8 lines of w pixels. */
static void store_row(pvr_ptr_t vram, const u16 *px, int ty, int w, int h) {
    u16 tile[64] __attribute__((aligned(32)));
    int m = (w < h ? w : h) / 8;
    for (int tx = 0; tx < w / 8; tx++) {
        const u16 *src = px + tx * 8;
        for (int k = 0; k < 64; k++) tile[k] = src[sTwidY[k] * w + sTwidX[k]];
        u32 at = (spread(tx % m) << 1 | spread(ty % m)) + (tx / m + ty / m) * m * m;
        pvr_txr_load(tile, (u8 *)vram + at * sizeof tile, sizeof tile);
    }
}

/* --- textured quads --------------------------------------------------------------------------------- */

typedef struct {
    pvr_list_t list;
    const pvr_poly_hdr_t *hdr;
    u8 blend_src, blend_dst;
    u32 argb, oargb;
} Style;

/* Texture coordinates of a point on the DS screen: u = ux * x + uy * y + u0 (1 = whole texture). */
typedef struct { float ux, uy, u0, vx, vy, v0; } Map;

typedef struct { float x0, y0, x1, y1; u32 layers; } Cell;

static Cell sCells[2][25];          /* the screen, divided by the windows */
static int sCellCount[2];

static u32 sUsed[2];                /* vertex bytes: translucent, punch-through */
static u8 *sBuffer[2];               /* where the 2D part of the TR and PT lists begins */
static float sDepth, sDepthBehind;
static const pvr_poly_hdr_t *sLastHdr;
static u32 sLastCmd, sLastMode2;
static pvr_poly_hdr_t sColorHdr;    /* no texture */

static inline float minf(float a, float b) { return a < b ? a : b; }
static inline float maxf(float a, float b) { return a > b ? a : b; }

/* Room for `size` bytes in the vertex buffer of a list, NULL when its part for 2D is used up. */
static u32 *reserve(pvr_list_t list, u32 size) {
    int i = list == PVR_LIST_PT_POLY;
    if (sUsed[i] + size > (i ? PT_BUDGET : TR_BUDGET)) return NULL;
    u32 *d = (u32 *)(sBuffer[i] + sUsed[i]);
    sUsed[i] += size;
    return d;
}

/* A convex polygon in screen order, as a strip. */
typedef struct { float x, y, u, v; } Corner;

/* A strip continues the last header when nothing but the vertices changes. */
static inline bool use_style(const Style *s) {
    pvr_poly_hdr_t h;
    h.cmd = s->hdr->cmd;
    h.mode2 = s->hdr->mode2;
    h.m0.list_type = s->list;
    h.m2.blend_src = s->blend_src;
    h.m2.blend_dst = s->blend_dst;
    h.m0.oargb_en = s->oargb != 0;
    if (s->hdr == sLastHdr && h.cmd == sLastCmd && h.mode2 == sLastMode2) return true;
    const u32 *w = (const u32 *)s->hdr;
    pvr_poly_hdr_t *d = (pvr_poly_hdr_t *)reserve(s->list, sizeof h);
    if (!d) return false;
    arch_dcache_alloc_line_with_value(d, h.cmd);
    for (int i = 1; i < 8; i++) ((u32 *)d)[i] = w[i];
    d->mode2 = h.mode2;
    sLastHdr = s->hdr;
    sLastCmd = h.cmd;
    sLastMode2 = h.mode2;
    return true;
}

static inline float next_depth(const Style *s) {
    return s->list == PVR_LIST_PT_POLY ? (sDepthBehind += 1e-9f) : (sDepth += 0.0625f);
}

static void emit(const Style *s, const Corner *c, int n) {
    if (!use_style(s)) return;
    float z = next_depth(s);
    pvr_vertex_t *v = (pvr_vertex_t *)reserve(s->list, n * sizeof *v);
    if (!v) return;
    for (int i = 0; i < n; i++, v++) {
        const Corner *p = &c[i & 1 ? n - 1 - i / 2 : i / 2];
        arch_dcache_alloc_line_with_value(v, i == n - 1 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX);
        v->x = p->x; v->y = p->y + GFX_TOP; v->z = z;
        v->u = p->u; v->v = p->v;
        v->argb = s->argb; v->oargb = s->oargb;
    }
}

/* A rectangle for the PVR: left and right, top and bottom, each with its texture coordinate. */
typedef struct { float x0, x1, y0, y1, u0, u1, v0, v1; } Rect;
#define KEPT_RECTS 4
static Rect sRects[KEPT_RECTS];     /* the last ones of emit_part, from index 0 on for each sprite */
static u32 sRectCount;

static inline void put_rect(const Style *s, const Rect *q) {
    if (!use_style(s)) return;
    float z = next_depth(s);
    pvr_vertex_t *v = (pvr_vertex_t *)reserve(s->list, 4 * sizeof *v);
    if (!v) return;
    float x = q->x0, y0 = q->y0, y1 = q->y1, u = q->u0, v0 = q->v0, v1 = q->v1;
    u32 argb = s->argb, oargb = s->oargb, end = PVR_CMD_VERTEX;
    for (int i = 0; i < 2; i++) {
        arch_dcache_alloc_line_with_value(v, PVR_CMD_VERTEX);
        v->x = x; v->y = y0; v->z = z; v->u = u; v->v = v0; v->argb = argb; v->oargb = oargb;
        v++;
        arch_dcache_alloc_line_with_value(v, end);
        v->x = x; v->y = y1; v->z = z; v->u = u; v->v = v1; v->argb = argb; v->oargb = oargb;
        v++;
        x = q->x1; u = q->u1;
        end = PVR_CMD_VERTEX_EOL;
    }
}

/* The part from l, t to e, b of the screen of the DS. */
static void emit_part(const Style *s, const Map *map, float l, float t, float e, float b, const DcRegion *r) {
    Rect *q = &sRects[sRectCount & (KEPT_RECTS - 1)];
    q->x0 = r->dx + (l - r->x0) * r->sx; q->x1 = r->dx + (e - r->x0) * r->sx;
    q->y0 = r->dy + (t - r->y0) * r->sy + GFX_TOP; q->y1 = r->dy + (b - r->y0) * r->sy + GFX_TOP;
    if (map->uy == 0.0f && map->vx == 0.0f) {
        q->u0 = map->ux * l + map->u0; q->u1 = map->ux * e + map->u0;
        q->v0 = map->vy * t + map->v0; q->v1 = map->vy * b + map->v0;
        sRectCount++;
        put_rect(s, q);
        return;
    }
    Corner c[4] = { { q->x0, q->y0 - GFX_TOP }, { q->x1, q->y0 - GFX_TOP }, { q->x1, q->y1 - GFX_TOP }, { q->x0, q->y1 - GFX_TOP } };
    for (int i = 0; i < 4; i++) {
        float x = i == 1 || i == 2 ? e : l, y = i >= 2 ? b : t;
        c[i].u = map->ux * x + map->uy * y + map->u0;
        c[i].v = map->vx * x + map->vy * y + map->v0;
    }
    emit(s, c, 4);
}

/* Cuts a polygon along one side of the texture: keeps the part where sign * (coord - limit) >= 0. */
static int cut(const Corner *in, int n, Corner *out, bool use_v, float limit, float sign) {
    int m = 0;
    for (int i = 0; i < n; i++) {
        const Corner *a = &in[i], *b = &in[i + 1 < n ? i + 1 : 0];
        float da = sign * ((use_v ? a->v : a->u) - limit), db = sign * ((use_v ? b->v : b->u) - limit);
        if (da >= 0.0f) out[m++] = *a;
        if ((da >= 0.0f) != (db >= 0.0f)) {
            float t = da / (da - db);
            out[m++] = (Corner){ a->x + (b->x - a->x) * t, a->y + (b->y - a->y) * t,
                                 a->u + (b->u - a->u) * t, a->v + (b->v - a->v) * t };
        }
    }
    return m;
}

/* Draws the part of a DS screen rectangle that lies in the region and in the windows that show the
 * layer. bounded: nothing is drawn outside the texture (otherwise it repeats). */
static bool draw_rect(int engine, u32 layer_bit, const Style *s, const Map *map, bool bounded,
                      float x0, float y0, float x1, float y1, const DcRegion *r) {
    bool any = false;
    for (int i = 0; i < sCellCount[engine]; i++) {
        const Cell *w = &sCells[engine][i];
        if (!(w->layers & layer_bit)) continue;
        float l = maxf(x0, w->x0), t = maxf(y0, w->y0), e = minf(x1, w->x1), b = minf(y1, w->y1);
        if (!r->whole) l = maxf(l, r->x0), t = maxf(t, r->y0), e = minf(e, r->x1), b = minf(b, r->y1);
        if (l >= e || t >= b) continue;
        if (!bounded) { emit_part(s, map, l, t, e, b, r); any = true; continue; }
        Corner c[2][8] = { { { l, t }, { e, t }, { e, b }, { l, b } } };
        int n = 4, k = 0;
        for (int j = 0; j < 4; j++) {
            Corner *p = &c[0][j];
            p->u = map->ux * p->x + map->uy * p->y + map->u0;
            p->v = map->vx * p->x + map->vy * p->y + map->v0;
            p->x = r->dx + (p->x - r->x0) * r->sx;
            p->y = r->dy + (p->y - r->y0) * r->sy;
        }
        n = cut(c[k], n, c[k ^ 1], false, 0.0f, 1.0f), k ^= 1;
        n = cut(c[k], n, c[k ^ 1], false, 1.0f, -1.0f), k ^= 1;
        n = cut(c[k], n, c[k ^ 1], true, 0.0f, 1.0f), k ^= 1;
        n = cut(c[k], n, c[k ^ 1], true, 1.0f, -1.0f), k ^= 1;
        if (n < 3) continue;
        emit(s, c[k], n);
        any = true;
    }
    return any;
}

static void fill(float x0, float y0, float x1, float y1, u32 argb) {
    Corner c[4] = { { x0, y0 }, { x1, y0 }, { x1, y1 }, { x0, y1 } };
    Style s = { PVR_LIST_TR_POLY, &sColorHdr, PVR_BLEND_SRCALPHA, PVR_BLEND_INVSRCALPHA, argb, 0 };
    emit(&s, c, 4);
}

static void texture_header(pvr_poly_hdr_t *hdr, pvr_ptr_t vram, int w, int h, u32 format, bool clamp) {
    pvr_poly_cxt_t cxt;
    pvr_poly_cxt_txr(&cxt, PVR_LIST_TR_POLY, format, w, h, vram, PVR_FILTER_BILINEAR);
    cxt.gen.culling = PVR_CULLING_NONE;
    cxt.gen.fog_type = PVR_FOG_DISABLE;
    cxt.txr.env = PVR_TXRENV_MODULATEALPHA;
    if (clamp) cxt.txr.uv_clamp = PVR_UVCLAMP_UV;
    pvr_poly_compile(hdr, &cxt);
}

/* --- brightness and blending ------------------------------------------------------------------------------ */

/* A colour effect: result = colour * scale + add. */
typedef struct { float scale, add; } Fade;

static void fade_step(Fade *f, u32 mode, u32 level) {
    float k = (level > 16 ? 16 : level) * (1.0f / 16.0f);
    if (mode != 1 && mode != 2) return;     /* 1: to white, 2: to black */
    f->scale *= 1.0f - k;
    f->add = f->add * (1.0f - k) + (mode == 1 ? k : 0.0f);
}

/* Brightness of a layer: the blend unit of its engine, then the master brightness. */
static Fade layer_fade(int engine, u32 layer_bit, bool blended) {
    Fade f = { 1.0f, 0.0f };
    u32 cnt = REG16(engine, 0x50), master = REG16(engine, 0x6c);
    if (!blended && cnt & layer_bit && (cnt & 0xc0) >= 0x80)
        fade_step(&f, (cnt >> 6 & 3) - 1, REG16(engine, 0x54) & 31);
    fade_step(&f, master >> 14, master & 31);
    return f;
}

static inline u32 level(float v) { return v <= 0.0f ? 0 : v >= 1.0f ? 255 : (u32)(v * 255.0f + 0.5f); }

/* Fills in colours and blending. eva, evb: weights of the layer and of what lies below, in
 * sixteenths. With a = 1 - evb/16 the usual alpha blending gives colour * (eva / (16 - evb)) * a
 * + below * (1 - a), which is what the DS computes. A weight of 16 for both is additive. */
static void set_style(Style *s, const Fade *f, int eva, int evb) {
    float scale = f->scale, add = f->add, alpha = 1.0f;
    if (eva > 16) eva = 16;
    if (evb > 16) evb = 16;
    s->blend_src = PVR_BLEND_SRCALPHA;
    s->blend_dst = PVR_BLEND_INVSRCALPHA;
    if (evb == 16) {
        s->blend_dst = PVR_BLEND_ONE;
        alpha = eva * (1.0f / 16.0f);
    } else if (evb > 0 || eva < 16) {
        float k = eva >= 16 - evb ? 1.0f : (float)eva / (16 - evb);
        alpha = (16 - evb) * (1.0f / 16.0f);
        scale *= k;
        add *= k;
    }
    u32 c = level(scale), o = level(add);
    s->argb = level(alpha) << 24 | c << 16 | c << 8 | c;
    s->oargb = o << 16 | o << 8 | o;
}

/* --- windows -------------------------------------------------------------------------------------------------- */

static void find_cells(int engine) {
    u32 cnt = REG32(engine, 0);
    Cell *out = sCells[engine];
    if (!(cnt & 0x6000)) {
        out[0] = (Cell){ 0, 0, SCREEN_W, SCREEN_H, 0x3f };
        sCellCount[engine] = 1;
        return;
    }
    int xs[6] = { 0, SCREEN_W }, ys[6] = { 0, SCREEN_H }, n = 2, count = 0;
    int win[2][4];
    for (int i = 0; i < 2; i++) {
        u32 h = REG16(engine, 0x40 + i * 2), v = REG16(engine, 0x44 + i * 2);
        int *w = win[i];
        w[0] = h >> 8, w[1] = h & 255, w[2] = v >> 8, w[3] = v & 255;
        if (w[1] <= w[0]) w[1] = SCREEN_W;      /* also: end 0 means the right edge */
        if (w[3] <= w[2] || w[3] > SCREEN_H) w[3] = SCREEN_H;
        if (w[2] > SCREEN_H) w[2] = SCREEN_H;
        if (!(cnt >> (13 + i) & 1)) continue;
        xs[n] = w[0], xs[n + 1] = w[1], ys[n] = w[2], ys[n + 1] = w[3];
        n += 2;
    }
    for (int i = 1; i < n; i++)                 /* sort both lists of edges */
        for (int j = i; j > 0; j--) {
            if (xs[j] < xs[j - 1]) { int t = xs[j]; xs[j] = xs[j - 1]; xs[j - 1] = t; }
            if (ys[j] < ys[j - 1]) { int t = ys[j]; ys[j] = ys[j - 1]; ys[j - 1] = t; }
        }
    u32 inside = REG16(engine, 0x48), outside = REG16(engine, 0x4a) & 0x3f;
    for (int j = 0; j + 1 < n; j++)
        for (int i = 0; i + 1 < n; i++) {
            if (xs[i] == xs[i + 1] || ys[j] == ys[j + 1]) continue;
            u32 layers = outside;
            for (int w = 1; w >= 0; w--)        /* window 0 wins */
                if (cnt >> (13 + w) & 1 && xs[i] >= win[w][0] && xs[i] < win[w][1]
                    && ys[j] >= win[w][2] && ys[j] < win[w][3]) layers = inside >> (w * 8) & 0x3f;
            out[count++] = (Cell){ xs[i], ys[j], xs[i + 1], ys[j + 1], layers };
        }
    sCellCount[engine] = count;
}

/* --- backgrounds ------------------------------------------------------------------------------------------------ */

enum { BG_NONE, BG_TEXT, BG_AFFINE, BG_TILES16, BG_BITMAP8, BG_BITMAP16 };

static int bg_type(int engine, int bg) {
    /* Rows: graphics mode. Columns: BG2, BG3. X: affine with 16-bit map or bitmap. */
    enum { T = BG_TEXT, A = BG_AFFINE, X = 100, N = BG_NONE };
    static const u8 kTypes[8][2] = { { T, T }, { T, A }, { A, A }, { T, X }, { A, X }, { X, X }, { N, N }, { N, N } };
    u32 mode = REG32(engine, 0) & 7;
    if (bg < 2) return mode < 6 ? BG_TEXT : BG_NONE;
    int type = kTypes[mode][bg - 2];
    if (type != X) return type;
    u32 cnt = REG16(engine, 8 + bg * 2);
    return !(cnt & 0x80) ? BG_TILES16 : cnt & 4 ? BG_BITMAP16 : BG_BITMAP8;
}

typedef struct {
    pvr_ptr_t vram[2];      /* the second one while the PVR may still read the old picture */
    u32 bytes[2];
    u8 cur;
    bool valid;
    u32 key;                /* registers it was built with */
    u32 stamp;              /* dc_vram_stamp when built */
    u32 checked;            /* dc_vram_stamp when last found up to date */
    u32 built_frame, used_frame;
    int engine, bg, type, w, h;
    u32 map_at, map_size, char_at, char_size;
    const u16 *ext_pal;     /* extended palette slot, or NULL */
    u32 rows;               /* palette rows in use */
    int box[4];             /* x0 y0 x1 y1 of the pixels that are not transparent */
    pvr_poly_hdr_t hdr;
} Layer;

static Layer sLayers[2][4];

static u16 sRow[3][8 * MAX_TEX] __attribute__((aligned(32)));
static u16 sPal[256];

static void describe(Layer *l, int engine, int bg, int type) {
    static const u16 kBitmap[4][2] = { { 128, 128 }, { 256, 256 }, { 512, 256 }, { 512, 512 } };
    u32 disp = REG32(engine, 0), cnt = REG16(engine, 8 + bg * 2);
    int size = cnt >> 14;
    l->engine = engine;
    l->bg = bg;
    l->type = type;
    l->map_at = (cnt >> 8 & 31) << 11;
    l->char_at = (cnt >> 2 & 15) << 14;
    if (engine == 0) {
        l->map_at += (disp >> 27 & 7) << 16;
        l->char_at += (disp >> 24 & 7) << 16;
    }
    if (type == BG_TEXT) {
        l->w = size & 1 ? 512 : 256;
        l->h = size & 2 ? 512 : 256;
        l->map_size = l->w * l->h / 32;
        l->char_size = cnt & 0x80 ? 0x10000 : 0x8000;
    } else if (type == BG_AFFINE || type == BG_TILES16) {
        l->w = l->h = 128 << size;
        l->map_size = l->w * l->h / (type == BG_AFFINE ? 64 : 32);
        l->char_size = type == BG_AFFINE ? 0x4000 : 0x10000;
    } else {
        l->w = kBitmap[size][0];
        l->h = kBitmap[size][1];
        l->map_at = (cnt >> 8 & 31) << 14;
        l->map_size = l->w * l->h * (type == BG_BITMAP16 ? 2 : 1);
        l->char_at = l->char_size = 0;
    }
    l->ext_pal = NULL;
    bool colors256 = type == BG_TILES16 || (type == BG_TEXT && cnt & 0x80);
    if (colors256 && disp & 0x40000000 && dc_pal_bg_ext[engine]) {
        int slot = bg < 2 && cnt & 0x2000 ? bg + 2 : bg;
        l->ext_pal = dc_pal_bg_ext[engine] + slot * 0x1000;
    }
}

static bool range_changed(const u32 *stamps, u32 block, u32 total, u32 at, u32 size, u32 since) {
    if (!size) return false;
    for (u32 b = at / block; b <= (at + size - 1) / block; b++)
        if (stamps[b % (total / block)] > since) return true;
    return false;
}

static bool rows_changed(const u32 *stamps, u32 rows, u32 since) {
    for (int i = 0; i < 16; i++)
        if (rows >> i & 1 && stamps[i] > since) return true;
    return false;
}

static bool layer_changed(const Layer *l) {
    u32 total = sizeof dc_vram_bg[0];
    const u32 *stamps = dc_stamp_bg[l->engine];
    return range_changed(stamps, DC_BG_BLOCK, total, l->map_at, l->map_size, l->stamp)
        || range_changed(stamps, DC_BG_BLOCK, total, l->char_at, l->char_size, l->stamp)
        || (l->ext_pal && dc_stamp_pal_ext[l->engine] > l->stamp)
        || rows_changed(dc_stamp_pal_bg[l->engine], l->rows, l->stamp);
}

/* Decodes row ty of 8x8 blocks into 8 lines of l->w pixels. */
static void decode_row(Layer *l, int ty, u16 *out) {
    const u8 *mem = dc_vram_bg[l->engine];
    u32 mask = sizeof dc_vram_bg[0] - 1, rows = l->rows;
    int w = l->w;
    if (l->type >= BG_BITMAP8) {
        for (int i = 0; i < 8 * w; i++) {
            u32 at = ty * 8 * w + i;
            if (l->type == BG_BITMAP8) {
                u32 p = mem[(l->map_at + at) & mask];
                out[i] = p ? sPal[p] : 0;
                rows |= 1u << (p >> 4);
            } else {
                u32 c = *(const u16 *)&mem[(l->map_at + at * 2) & mask];
                out[i] = c & 0x8000 ? to_1555(c) | OPAQUE : 0;
            }
        }
        l->rows = rows;
        return;
    }
    bool bpp4 = l->type == BG_TEXT && l->char_size == 0x8000;
    for (int tx = 0; tx < w / 8; tx++, out += 8) {
        u32 e;
        if (l->type == BG_AFFINE) {
            e = mem[(l->map_at + ty * (w / 8) + tx) & mask];
        } else {
            u32 at = l->type == BG_TILES16 ? ty * (w / 8) + tx
                : ((ty >> 5) * (w >> 8) + (tx >> 5)) * 0x400 + (ty & 31) * 32 + (tx & 31);
            e = *(const u16 *)&mem[(l->map_at + at * 2) & mask];
        }
        u32 fx = e & 0x400 ? 7 : 0, fy = e & 0x800 ? 7 : 0, pal = e >> 12;
        const u8 *tile = &mem[(l->char_at + (e & 0x3ff) * (bpp4 ? 32 : 64)) & mask];
        if (bpp4) {
            const u16 *colors = sPal + pal * 16;
            rows |= 1u << pal;
            for (int y = 0; y < 8; y++) {
                u32 line = ((const u32 *)tile)[y ^ fy];
                for (int x = 0; x < 8; x++) {
                    u32 p = line >> ((x ^ fx) * 4) & 15;
                    out[y * w + x] = p ? colors[p] : 0;
                }
            }
        } else if (l->ext_pal) {
            const u16 *colors = l->ext_pal + pal * 256;
            for (int y = 0; y < 8; y++)
                for (int x = 0; x < 8; x++) {
                    u32 p = tile[(y ^ fy) * 8 + (x ^ fx)];
                    out[y * w + x] = p ? to_1555(colors[p]) | OPAQUE : 0;
                }
        } else {
            for (int y = 0; y < 8; y++)
                for (int x = 0; x < 8; x++) {
                    u32 p = tile[(y ^ fy) * 8 + (x ^ fx)];
                    out[y * w + x] = p ? sPal[p] : 0;
                    rows |= 1u << (p >> 4);
                }
        }
    }
    l->rows = rows;
}

/* Adds 8 decoded lines to the box of visible pixels. */
static void grow_box(Layer *l, const u16 *line, int y) {
    for (int i = 0; i < 8; i++, y++, line += l->w) {
        int a = 0, b = l->w;
        while (a < b && !line[a]) a++;
        if (a == b) continue;
        while (!line[b - 1]) b--;
        if (a < l->box[0]) l->box[0] = a;
        if (b > l->box[2]) l->box[2] = b;
        if (y < l->box[1]) l->box[1] = y;
        l->box[3] = y + 1;
    }
}

/* The enlarged picture of a layer. The first one is found by the layer as a whole, so it is composed twice. */
static const HiresTex *enlarged_layer(Layer *l) {
    static u32 missed[2][4];            /* picture in which a layer was not found: a changing text costs this once */
    u32 *last = &missed[l->engine][l->bg];
    HiresKey k;
    if (sFrame - *last < 60) { *last = sFrame; return NULL; }
    hires_begin(&k, 2, 7, l->w, l->h, 0);
    for (int ty = 0; ty < l->h / 8; ty++) {
        decode_row(l, ty, sRow[0]);
        grow_box(l, sRow[0], ty * 8);
        for (int i = 0; i < l->w * 8; i++) if (sRow[0][i]) sRow[0][i] = to_1555(sRow[0][i]) | OPAQUE;
        hires_add(&k, sRow[0], l->w * 16);
    }
    const HiresTex *t = hires_find(&k);
    if (!t) *last = sFrame;
    return t;
}

static void enlarged_header(pvr_poly_hdr_t *hdr, const HiresTex *t, pvr_ptr_t vram, bool clamp) {
    if (t->copy) hires_upload(t, vram);
    texture_header(hdr, (pvr_ptr_t)(uintptr_t)t->at, 1 << t->w, 1 << t->h, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_TWIDDLED, clamp);
    hdr->mode3 = hires_mode3(t, t->copy ? vram : NULL);
}

static void free_layer_slot(Layer *l, int i) {
    if (l->vram[i]) pvr_mem_free(l->vram[i]);
    l->vram[i] = NULL;
    l->bytes[i] = 0;
}

int dc_background_bounds(int engine, int bg, int out[4]) {
    const Layer *l = &sLayers[engine][bg];
    if (!l->valid || l->box[3] == 0) return 0;
    for (int i = 0; i < 4; i++) out[i] = l->box[i];
    return 1;
}

static void start_layer(Layer *l) {
    l->rows = 0;
    l->box[0] = l->w, l->box[1] = l->h, l->box[2] = l->box[3] = 0;
}

static bool build_layer(Layer *l) {
    u32 bytes = l->w * l->h * 2;
    const HiresTex *t = NULL;
    /* Another slot than the one the PVR is reading, unless that one is no longer in use. */
    if (l->valid && sFrame - l->used_frame < IDLE_FRAMES) l->cur ^= 1;
    dc_wait_render();
    for (int i = 0; i < 256; i++) sPal[i] = to_1555(dc_pal_bg[l->engine][i]) | OPAQUE;
    if (hires_on) {
        start_layer(l);
        t = enlarged_layer(l);
        if (t) bytes = t->copy ? t->bytes : 0;
    }
    if (l->bytes[l->cur] != bytes) {
        free_layer_slot(l, l->cur);
        l->vram[l->cur] = bytes ? pvr_mem_malloc(bytes) : NULL;
        if (bytes && !l->vram[l->cur]) return false;
        l->bytes[l->cur] = bytes;
    }
    pvr_ptr_t vram = l->vram[l->cur];
    if (t) {
        enlarged_header(&l->hdr, t, vram, false);
        goto built;
    }
    start_layer(l);
    int w = l->w, last = l->h / 8 - 1;
    u16 *prev = NULL, *cur = sRow[0], *next = sRow[1];
    decode_row(l, 0, cur);
    for (int ty = 0; ty <= last; ty++) {
        if (ty < last) decode_row(l, ty + 1, next);
        grow_box(l, cur, ty * 8);
        for (int y = 0; y < 8; y++)
            fill_edges(y ? cur + (y - 1) * w : prev ? prev + 7 * w : NULL, cur + y * w,
                       y < 7 ? cur + (y + 1) * w : ty < last ? next : NULL, w);
        store_row(vram, cur, ty, w, l->h);
        u16 *spare = prev ? prev : sRow[2];
        prev = cur;
        cur = next;
        next = spare;
    }
    texture_header(&l->hdr, vram, w, l->h, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_TWIDDLED, false);
built:
    l->stamp = l->checked = dc_vram_stamp;
    l->built_frame = sFrame;
    l->valid = true;
    return true;
}

/* The up-to-date texture of a background, or NULL. */
static Layer *get_layer(int engine, int bg) {
    Layer *l = &sLayers[engine][bg];
    int type = bg_type(engine, bg);
    if (type == BG_NONE) return NULL;
    u32 key = (REG16(engine, 8 + bg * 2) & 0xffbc) | type << 16 | (REG32(engine, 0) >> 24 & 0x7f) << 20;
    if (!l->valid || l->key != key || (l->checked != dc_vram_stamp && layer_changed(l))) {
        describe(l, engine, bg, type);
        l->key = key;
        if (l->w > MAX_TEX || !build_layer(l)) {
            l->valid = false;
            return NULL;
        }
    }
    l->checked = dc_vram_stamp;
    l->used_frame = sFrame;
    return l;
}

/* Gives back texture memory of replaced and of long unused backgrounds. */
static void collect_layers(void) {
    for (int i = 0; i < 8; i++) {
        Layer *l = &sLayers[i >> 2][i & 3];
        if (l->vram[l->cur ^ 1] && sFrame - l->built_frame > IDLE_FRAMES) free_layer_slot(l, l->cur ^ 1);
        if (l->vram[l->cur] && sFrame - l->used_frame > 120) {
            free_layer_slot(l, l->cur);
            l->valid = false;
        }
    }
}

/* affine: four registers in place of those of the engine, or NULL. */
static void draw_background(int engine, int bg, bool behind, int layer, const u32 *affine) {
    int count;
    const DcRegion *r = dc_layout_regions(engine, layer, &count);
    if (!count) return;
    Layer *l = get_layer(engine, bg);
    if (!l) return;
    u32 bit = 1u << bg, blend = REG16(engine, 0x50);
    bool blended = (blend & 0xc0) == 0x40 && blend & bit;
    Fade f = layer_fade(engine, bit, blended);
    Style s = { .list = behind ? PVR_LIST_PT_POLY : PVR_LIST_TR_POLY, .hdr = &l->hdr };
    u32 weights = REG16(engine, 0x52);
    set_style(&s, &f, blended && !behind ? weights & 31 : 16, blended && !behind ? weights >> 8 & 31 : 0);
    Map m = { 0 };
    float iw = 1.0f / l->w, ih = 1.0f / l->h;
    bool bounded = false;
    if (l->type == BG_TEXT) {
        m.ux = iw;
        m.vy = ih;
        m.u0 = (REG16(engine, 0x10 + bg * 4) & 511) * iw;
        m.v0 = (REG16(engine, 0x12 + bg * 4) & 511) * ih;
    } else {
        u32 regs[4], a = 0x20 + (bg - 2) * 0x10;
        float k = 1.0f / 256.0f;
        for (int i = 0; i < 4; i++) regs[i] = affine ? affine[i] : REG32(engine, a + i * 4);
        m.ux = (s16)regs[0] * k * iw;
        m.uy = (s16)(regs[0] >> 16) * k * iw;
        m.vx = (s16)regs[1] * k * ih;
        m.vy = (s16)(regs[1] >> 16) * k * ih;
        m.u0 = ((s32)(regs[2] << 4) >> 4) * k * iw;
        m.v0 = ((s32)(regs[3] << 4) >> 4) * k * ih;
        bounded = !(REG16(engine, 8 + bg * 2) & 0x2000);
    }
    for (int i = 0; i < count; i++) draw_rect(engine, bit, &s, &m, bounded, 0, 0, SCREEN_W, SCREEN_H, &r[i]);
}

/* --- sprites -------------------------------------------------------------------------------------------------------- */

#define SPRITE_TEXTURES 256
#define SPRITE_HASH 128
#define KEY_NONE 0xffffffffu

typedef struct Sprite {
    u32 key;
    struct Sprite *next;    /* in the hash chain */
    u32 stamp, checked, used_frame;
    pvr_ptr_t vram;
    u32 bytes;
    u8 engine, w, h;
    u32 at, size;           /* the tile memory it was made from */
    u32 rows;               /* palette rows in use */
    pvr_poly_hdr_t hdr;
} Sprite;

static Sprite sSprites[SPRITE_TEXTURES];
static Sprite *sHash[SPRITE_HASH];

static inline u32 hash_of(u32 key) { return (key ^ key >> 7 ^ key >> 17) % SPRITE_HASH; }

static void forget_sprite(Sprite *s) {
    if (s->key == KEY_NONE) return;
    Sprite **p = &sHash[hash_of(s->key)];
    while (*p != s) p = &(*p)->next;
    *p = s->next;
    s->key = KEY_NONE;
}

static bool sprite_changed(const Sprite *s) {
    return range_changed(dc_stamp_obj[s->engine], DC_OBJ_BLOCK, sizeof dc_vram_obj[0], s->at, s->size, s->stamp)
        || rows_changed(dc_stamp_pal_obj[s->engine], s->rows, s->stamp);
}

/* An entry whose texture memory the PVR no longer reads, with room for the given size (0: it has an enlarged
 * picture, which lies elsewhere). */
static Sprite *new_sprite(u32 bytes) {
    Sprite *empty = NULL, *oldest = NULL;
    dc_wait_render();
    for (int i = 0; i < SPRITE_TEXTURES; i++) {
        Sprite *s = &sSprites[i];
        if (!s->vram && s->key == KEY_NONE) {
            empty = s;
        } else if (sFrame - s->used_frame >= IDLE_FRAMES) {
            if (s->key == KEY_NONE && s->bytes == bytes) return s;
            if (!oldest || s->used_frame < oldest->used_frame) oldest = s;
        }
    }
    if (!empty && oldest) {
        forget_sprite(oldest);
        if (oldest->bytes == bytes) return oldest;
        if (oldest->vram) pvr_mem_free(oldest->vram);
        oldest->vram = NULL;
        empty = oldest;
    }
    if (!empty) return NULL;
    if (!bytes) { empty->bytes = 0; return empty; }
    empty->vram = pvr_mem_malloc(bytes);
    if (!empty->vram && oldest && oldest->vram) {   /* texture memory is full: give back all idle ones */
        for (int i = 0; i < SPRITE_TEXTURES; i++) {
            Sprite *s = &sSprites[i];
            if (!s->vram || sFrame - s->used_frame < IDLE_FRAMES) continue;
            forget_sprite(s);
            pvr_mem_free(s->vram);
            s->vram = NULL;
        }
        empty->vram = pvr_mem_malloc(bytes);
    }
    empty->bytes = bytes;
    return empty->vram ? empty : NULL;
}

/* How the tiles of a sprite lie in memory. */
typedef struct { u32 at, row; bool bitmap, bpp8; } ObjLayout;

static ObjLayout obj_layout(int engine, u32 a0, u32 a2, int w) {
    u32 disp = REG32(engine, 0), tile = a2 & 0x3ff;
    ObjLayout o = { .bitmap = (a0 >> 10 & 3) == 3, .bpp8 = a0 >> 13 & 1 };
    if (o.bitmap) {
        if (disp & 0x40) {                      /* one-dimensional, 128 or 256 bytes per step */
            o.at = tile * (disp & 0x400000 ? 256 : 128);
            o.row = w * 2 * 8;
        } else {                                /* a picture 128 or 256 pixels wide */
            u32 mask = disp & 0x20 ? 31 : 15;
            o.at = (tile & mask) * 16 + (tile & ~mask) * 128;
            o.row = (mask + 1) * 8 * 2 * 8;
        }
    } else if (disp & 0x10) {                   /* one-dimensional, 32 << n bytes per step */
        o.at = tile * (32 << (disp >> 20 & 3));
        o.row = w * (o.bpp8 ? 8 : 4);
    } else {                                    /* 32 x 32 tiles */
        o.at = (o.bpp8 ? tile & ~1 : tile) * 32;
        o.row = 0x400;
    }
    return o;
}

/* The same picture with every pixel twice as wide and high. Filtered at a scale between 1 and 2 it keeps all
 * strokes equally thick, which the plain one does not. */
static void store_doubled(pvr_ptr_t vram, const u16 *px, int w, int h) {
    static u16 line[8 * 128] __attribute__((aligned(32)));
    for (int ty = 0; ty < h / 4; ty++) {
        for (int y = 0; y < 8; y++) {
            const u16 *src = px + ((ty * 8 + y) >> 1) * w;
            u16 *out = line + y * w * 2;
            for (int x = 0; x < w; x++) out[x * 2] = out[x * 2 + 1] = src[x];
        }
        store_row(vram, line, ty, w * 2, h * 2);
    }
}

static void build_sprite(Sprite *s, const ObjLayout *o, u32 pal, bool doubled) {
    static u16 px[64 * 64] __attribute__((aligned(32)));
    const u8 *mem = dc_vram_obj[s->engine];
    const u16 *colors = dc_pal_obj[s->engine] + (o->bpp8 || o->bitmap ? 0 : pal * 16);
    u32 mask = sizeof dc_vram_obj[0] - 1;
    int w = s->w, h = s->h;
    s->rows = o->bitmap ? 0 : o->bpp8 ? 0xffff : 1u << pal;
    for (int ty = 0; ty < h / 8; ty++) {
        u32 row = o->at + ty * o->row;
        for (int y = 0; y < 8; y++) {
            u16 *out = px + (ty * 8 + y) * w;
            for (int x = 0; x < w; x++) {
                if (o->bitmap) {
                    u32 c = *(const u16 *)&mem[(row + y * (o->row / 8) + x * 2) & mask];
                    out[x] = c & 0x8000 ? to_1555(c) | OPAQUE : 0;
                    continue;
                }
                u32 at = o->bpp8 ? row + (x >> 3) * 64 + y * 8 + (x & 7)
                                 : row + (x >> 3) * 32 + y * 4 + (x >> 1 & 3);
                u32 p = mem[at & mask];
                if (!o->bpp8) p = x & 1 ? p >> 4 : p & 15;
                out[x] = p ? to_1555(colors[p]) | OPAQUE : 0;
            }
        }
    }
    for (int y = 0; y < h; y++)
        fill_edges(y ? px + (y - 1) * w : NULL, px + y * w, y + 1 < h ? px + (y + 1) * w : NULL, w);
    if (doubled) {
        store_doubled(s->vram, px, w, h);
        w *= 2;
        h *= 2;
    } else {
        for (int ty = 0; ty < h / 8; ty++) store_row(s->vram, px + ty * 8 * w, ty, w, h);
    }
    texture_header(&s->hdr, s->vram, w, h, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_TWIDDLED, true);
}

/* The enlarged picture of a sprite, or NULL. */
static const HiresTex *__attribute__((noinline)) enlarged_sprite(int engine, const ObjLayout *o, u32 pal, int w, int h) {
    const u8 *mem = dc_vram_obj[engine];
    u32 mask = sizeof dc_vram_obj[0] - 1, line = o->bitmap ? w * 2 : w * (o->bpp8 ? 8 : 4), colors = 0;
    u32 lines = o->bitmap ? h : h / 8, step = o->bitmap ? o->row / 8 : o->row;
    HiresKey k;
    hires_begin(&k, 1, o->bitmap ? 7 : o->bpp8 ? 4 : 3, w, h, !o->bitmap);
    for (u32 y = 0; y < lines; y++) {
        u32 at = (o->at + y * step) & mask;
        if (at + line > sizeof dc_vram_obj[0]) return NULL;
        hires_add(&k, mem + at, line);
        for (u32 i = 0; i < line && !o->bitmap; i++) {
            u32 v = mem[at + i];
            if (!o->bpp8) v = (v & 15) > v >> 4 ? v & 15 : v >> 4;
            if (v > colors) colors = v;
        }
    }
    if (!o->bitmap) hires_add(&k, dc_pal_obj[engine] + (o->bpp8 ? 0 : pal * 16), (colors + 1) * 2);
    return hires_find(&k);
}

static Sprite *get_sprite(int engine, u32 a0, u32 a1, u32 a2, int w, int h, bool doubled) {
    u32 disp = REG32(engine, 0);
    u32 mode = (disp >> 4 & 7) | (disp >> 20 & 7) << 3;     /* mapping */
    bool bitmap = (a0 >> 10 & 3) == 3, bpp8 = a0 >> 13 & 1;
    u32 pal = bitmap || bpp8 ? 0 : a2 >> 12;
    u32 key = (a2 & 0x3ff) | pal << 10 | (a0 >> 14) << 14 | (a1 >> 14) << 16 | (u32)bpp8 << 18
        | (u32)bitmap << 19 | mode << 20 | (u32)engine << 26 | (u32)doubled << 27;
    Sprite *s = sHash[hash_of(key)];
    while (s && s->key != key) s = s->next;
    if (s && s->checked != dc_vram_stamp && sprite_changed(s)) {
        forget_sprite(s);       /* the PVR may still read it, so make a new one */
        s = NULL;
    }
    if (!s) {
        ObjLayout o = obj_layout(engine, a0, a2, w);
        const HiresTex *t = hires_on ? enlarged_sprite(engine, &o, pal, w, h) : NULL;
        s = new_sprite(!t ? w * h * (doubled ? 8 : 2) : t->copy ? t->bytes : 0);
        if (!s) return NULL;
        s->engine = engine;
        s->w = w;
        s->h = h;
        s->at = o.at;
        s->size = o.row * (h / 8);
        s->stamp = dc_vram_stamp;
        if (t) {
            enlarged_header(&s->hdr, t, s->vram, true);
            s->rows = o.bitmap ? 0 : o.bpp8 ? 0xffff : 1u << pal;
        } else build_sprite(s, &o, pal, doubled);
        s->key = key;
        s->next = sHash[hash_of(key)];
        sHash[hash_of(key)] = s;
    }
    s->checked = dc_vram_stamp;
    s->used_frame = sFrame;
    return s;
}

/* The visible entries of the sprite table for each priority, the last one first. */
typedef struct { u8 count, index[128]; } VisibleSprites;
static VisibleSprites sVisible[4], sSetVisible[4];

static void find_sprites(const u16 *oam, int entries, VisibleSprites *out) {
    const u16 *o = oam + (entries - 1) * 4;
    for (int p = 0; p < 4; p++) out[p].count = 0;
    for (int i = entries - 1; i >= 0; i--, o -= 4) {
        u32 a0 = o[0];
        __builtin_prefetch(o - 16);
        if ((a0 & 0x300) == 0x200 || (a0 & 0xc00) == 0x800 || a0 >= 0xc000) continue;
        u32 p = o[2] >> 10 & 3;
        out[p].index[out[p].count++] = (u8)i;
    }
}

/* The DS puts all sprites into one picture before it blends it, so a blended sprite that lies exactly
 * on another one does not show twice. The tiles of the rainbow before the camera rely on it. */
static bool same_sprite(const u16 *oam, u32 a, u32 b) {
    const u16 *p = oam + a * 4, *q = oam + b * 4;
    if (p[0] != q[0] || p[2] != q[2]) return false;
    if (!(p[0] & 0x100)) return p[1] == q[1];
    if ((p[1] ^ q[1]) & 0xc1ff) return false;
    p = oam + (p[1] >> 9 & 31) * 16 + 3;
    q = oam + (q[1] >> 9 & 31) * 16 + 3;
    return p[0] == q[0] && p[4] == q[4] && p[8] == q[8] && p[12] == q[12];
}

/* Most sprites stay as they are from one picture to the next: panels, the digits that do not change, what lies
 * outside of all regions. What came out for the n-th sprite of a picture is kept for the next one, for the same
 * words of the sprite table and the same surroundings (env: a sum over everything else that draw_sprites reads). */
typedef struct {
    u32 a01, a2, env, key;          /* key: of the sprite then */
    Sprite *s;                      /* NULL: nothing to draw */
    u32 argb, oargb;
    u8 list, blend_src, blend_dst, rects;       /* rects: 0 not valid, else their number + 1 */
    Rect rect[KEPT_RECTS];
} __attribute__((aligned(32))) Kept;
#define KEPT_MAX 256
static Kept sKept[KEPT_MAX];
static u32 sKeptAt;

static inline u32 add_words(u32 sum, const void *p, u32 bytes) {
    const u32 *w = p;
    for (u32 n = bytes / 4; n; n--) sum = (sum << 5 | sum >> 27) + *w++;
    return sum;
}

static bool draw_kept(const Kept *k) {
    Sprite *s = k->s;
    if (!s) return true;
    if (s->key != k->key || (s->checked != dc_vram_stamp && sprite_changed(s))) return false;
    s->checked = dc_vram_stamp;
    s->used_frame = sFrame;
    Style style = { k->list, &s->hdr, k->blend_src, k->blend_dst, k->argb, k->oargb };
    for (int i = 0; i < k->rects - 1; i++) put_rect(&style, &k->rect[i]);
    return true;
}

/* Draws the sprites of one priority, the first table entry on top. */
static void draw_sprites(int engine, u32 priority, bool behind, int layer, const DcSpriteSet *set) {
    static const u8 kSize[3][4][2] = {
        { { 8, 8 }, { 16, 16 }, { 32, 32 }, { 64, 64 } },
        { { 16, 8 }, { 32, 8 }, { 32, 16 }, { 64, 32 } },
        { { 8, 16 }, { 8, 32 }, { 16, 32 }, { 32, 64 } },
    };
    const VisibleSprites *visible = &sVisible[priority];
    if (set) {
        find_sprites(set->oam, set->count, sSetVisible);
        visible = &sSetVisible[priority];
    }
    int count, sprites = visible->count;
    if (!sprites) return;
    const DcRegion *regions = dc_layout_regions(engine, layer, &count);
    if (!count) return;
    const u16 *oam = set ? set->oam : dc_oam[engine];
    u32 blend = set ? set->blend : REG16(engine, 0x50), weights = set ? set->weights : REG16(engine, 0x52);
    u32 shaded = 0;
    int mixed = 0;
    u8 mixed_index[8];
    Fade normal = layer_fade(engine, 0x10, false), blended = layer_fade(engine, 0x10, true);
    u32 disp = REG32(engine, 0) & 0x700070;
    bool shades = false;
    for (int k = 0; k < count; k++) if (regions[k].shade > 0.0f) shades = true;
    u32 env = add_words((u32)engine << 1 | behind | disp << 8, regions, count * sizeof *regions);
    env = add_words(env, sCells[engine], sCellCount[engine] * sizeof(Cell));
    env = add_words(add_words(env, &normal, sizeof normal), &blended, sizeof blended);
    env = ((env << 5 | env >> 27) + blend) * 0x9e3779b1u + weights;
    for (int j = 0; j < sprites; j++) {
        u32 i = visible->index[j], a0 = oam[i * 4], a1 = oam[i * 4 + 1], a2 = oam[i * 4 + 2];
        bool affine = a0 & 0x100;
        u32 mode = a0 >> 10 & 3, shape = a0 >> 14, a01 = a0 | a1 << 16;
        Kept *kept = &sKept[sKeptAt < KEPT_MAX - 1 ? sKeptAt++ : KEPT_MAX - 1];
        __builtin_prefetch(kept + 1);
        if (kept->a01 == a01 && kept->a2 == a2 && kept->env == env && kept->rects && draw_kept(kept)) continue;
        int w = kSize[shape][a1 >> 14][0], h = kSize[shape][a1 >> 14][1];
        int bw = w, bh = h;                             /* the box on the screen */
        if (affine && a0 & 0x200) bw *= 2, bh *= 2;
        int x = a1 & 511, y = a0 & 255;
        if (x >= 256) x -= 512;
        /* Lines count modulo 256: a box may reach in from above, a tall one at both ends. */
        bool twice = y < SCREEN_H && y + bh > 256;
        if (y >= SCREEN_H) y -= 256;
        if (x + bw <= 0 || x >= SCREEN_W || y + bh <= 0) continue;
        if (mode == 1) {
            int k = 0;
            while (k < mixed && !same_sprite(oam, i, mixed_index[k])) k++;
            if (k < mixed) continue;
            if (mixed < 8) mixed_index[mixed++] = (u8)i;
        }

        u32 kind = dc_layout_kind(engine, x, y, bw, bh);
        bool keep = !affine && !twice && !shades && mode != 1;
        sRectCount = 0;
again:;
        Sprite *s = NULL;
        Style style = { .list = behind ? PVR_LIST_PT_POLY : PVR_LIST_TR_POLY };
        Map m = { 0 };
        for (int k = 0; k < count; k++) {
            const DcRegion *r = &regions[k];
            if (r->pick && r->pick != kind) continue;
            if (r->whole) {
                float cx = x + bw * 0.5f, cy = y + bh * 0.5f;
                if (cx < r->x0 || cx >= r->x1 || cy < r->y0 || cy >= r->y1) continue;
            } else if (x + bw <= r->x0 || x >= r->x1 || y + bh <= r->y0 || y >= r->y1) continue;
            if (!s) {
                s = get_sprite(engine, a0, a1, a2, w, h, r->sx > 1.0f && r->sx < 2.0f);
                if (!s) { keep = false; break; }     /* no texture memory: try again */
                style.hdr = &s->hdr;
                float iw = 1.0f / w, ih = 1.0f / h;
                if (affine) {
                    const u16 *p = oam + (a1 >> 9 & 31) * 16 + 3;
                    float f = 1.0f / 256.0f, cx = x + bw * 0.5f, cy = y + bh * 0.5f;
                    m.ux = (s16)p[0] * f * iw, m.uy = (s16)p[4] * f * iw;
                    m.vx = (s16)p[8] * f * ih, m.vy = (s16)p[12] * f * ih;
                    m.u0 = 0.5f - m.ux * cx - m.uy * cy;
                    m.v0 = 0.5f - m.vx * cx - m.vy * cy;
                } else {
                    m.ux = a1 & 0x1000 ? -iw : iw;
                    m.vy = a1 & 0x2000 ? -ih : ih;
                    m.u0 = a1 & 0x1000 ? 1.0f + x * iw : -x * iw;
                    m.v0 = a1 & 0x2000 ? 1.0f + y * ih : -y * ih;
                }
                if (mode == 3) {
                    int alpha = (a2 >> 12) + 1;
                    set_style(&style, &blended, alpha, 16 - alpha);
                } else if (mode == 1 || (blend & 0xd0) == 0x50) {
                    set_style(&style, &blended, weights & 31, weights >> 8 & 31);
                } else {
                    set_style(&style, &normal, 16, 0);
                }
            }
            if (r->shade > 0.0f && !(shaded >> k & 1)) {
                shaded |= 1u << k;
                fill(r->dx, r->dy, r->dx + (r->x1 - r->x0) * r->sx, r->dy + (r->y1 - r->y0) * r->sy,
                     level(r->shade * normal.scale) << 24);
            }
            draw_rect(engine, 0x10, &style, &m, affine, x, y, x + bw, y + bh, r);
        }
        if (twice) {
            twice = false;
            y -= 256;
            goto again;
        }
        if (keep && sRectCount <= KEPT_RECTS) {
            *kept = (Kept){ a01, a2, env, s ? s->key : 0, sRectCount ? s : NULL, style.argb, style.oargb,
                            style.list, style.blend_src, style.blend_dst, sRectCount + 1 };
            memcpy(kept->rect, sRects, sRectCount * sizeof(Rect));
        }
    }
}

/* --- video memory shown directly (movies) ------------------------------------------------------------------------------ */

static struct {
    pvr_ptr_t vram[2];
    pvr_poly_hdr_t hdr[2];
    u8 cur;
    u32 block, generation, used_frame;
} sBitmap;

static bool upload_bitmap(u32 block) {
    if (sBitmap.vram[0] && sBitmap.block == block && sBitmap.generation == dc_tex_generation) return true;
    if (!sBitmap.vram[0]) {
        for (int i = 0; i < 2; i++) {
            sBitmap.vram[i] = pvr_mem_malloc(256 * 256 * 2);
            if (!sBitmap.vram[i]) {
                if (i) pvr_mem_free(sBitmap.vram[0]);
                sBitmap.vram[0] = NULL;
                return false;
            }
            texture_header(&sBitmap.hdr[i], sBitmap.vram[i], 256, 256,
                           PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_NONTWIDDLED, true);
        }
    }
    dc_wait_render();
    sBitmap.cur ^= 1;
    sBitmap.block = block;
    sBitmap.generation = dc_tex_generation;
    const u32 *src = (const u32 *)&dc_vram_tex[block * 0x20000];
    u32 line[128] __attribute__((aligned(32)));
    for (int y = 0; y < SCREEN_H; y++, src += 128) {
        for (int x = 0; x < 128; x++) {
            u32 c = src[x];         /* two pixels */
            line[x] = (c & 0x001f001f) << 10 | (c & 0x03e003e0) | (c >> 10 & 0x001f001f) | 0x80008000;
        }
        pvr_txr_load(line, (u8 *)sBitmap.vram[sBitmap.cur] + y * 512, 512);
    }
    return true;
}

static void draw_bitmap(void) {
    static const DcRegion kFull = { 0, 0, SCREEN_W, SCREEN_H, 0, 0, 2.5f, 2.5f, 0 };
    if (!upload_bitmap(REG32(0, 0) >> 18 & 3)) return;
    sBitmap.used_frame = sFrame;
    Fade f = { 1.0f, 0.0f };
    fade_step(&f, REG16(0, 0x6c) >> 14, REG16(0, 0x6c) & 31);
    Style s = { .list = PVR_LIST_TR_POLY, .hdr = &sBitmap.hdr[sBitmap.cur] };
    set_style(&s, &f, 16, 0);
    Map m = { .ux = 1.0f / 256.0f, .vy = 1.0f / 256.0f };
    sCells[0][0] = (Cell){ 0, 0, SCREEN_W, SCREEN_H, 0x3f };
    sCellCount[0] = 1;
    draw_rect(0, 1, &s, &m, false, 0, 0, SCREEN_W, SCREEN_H, &kFull);
}

static void collect_bitmap(void) {
    if (!sBitmap.vram[0] || sFrame - sBitmap.used_frame < 120) return;
    pvr_mem_free(sBitmap.vram[0]);
    pvr_mem_free(sBitmap.vram[1]);
    sBitmap.vram[0] = sBitmap.vram[1] = NULL;
}

/* --- frame --------------------------------------------------------------------------------------------------------------- */

/* The effect of the main engine on the 3D picture: a quad above it with alpha 1 - scale whose colour
 * makes up for the added brightness. Without BG0 the backdrop colour covers the 3D picture. */
static void fade_3d(bool visible, bool blend_unit) {
    Fade f = { 1.0f, 0.0f };
    if (blend_unit) f = layer_fade(0, visible ? 1 : 0x20, false);
    else fade_step(&f, REG16(0, 0x6c) >> 14, REG16(0, 0x6c) & 31);
    if (!visible) {
        u32 c = dc_pal_bg[0][0], argb = 0xff;
        for (int i = 0; i < 3; i++) argb = argb << 8 | level((c >> (i * 5) & 31) * (1.0f / 31.0f) * f.scale + f.add);
        fill(0, 0, 640, 480, argb);
    } else if (f.scale < 1.0f) {
        u32 c = level(f.add / (1.0f - f.scale));
        fill(0, 0, 640, 480, level(1.0f - f.scale) << 24 | c << 16 | c << 8 | c);
    }
}

/* The white or black cover of a view while its player is put back on the track. */
static void fade_halves(void) {
    for (int i = 0; dc_split && dc_split->active && i < 2; i++) {
        if (dc_split->fade[i] <= 0.0f) continue;
        fill(0, i * 240, 640, i * 240 + 240, level(dc_split->fade[i]) << 24 | (dc_split->fade_black[i] ? 0 : 0xffffff));
    }
}

/* Backgrounds and sprites of an engine from the lowest priority to the highest. */
static void draw_engine(int engine) {
    u32 disp = REG32(engine, 0), planes = disp >> 8 & 0x1f;
    bool has_3d = engine == 0 && disp & 8;
    int priority_3d = has_3d && planes & 1 ? REG16(0, 8) & 3 : 4;
    const DcSplit *split = dc_split && dc_split->active ? dc_split : NULL;
    find_cells(engine);
    if (planes & 0x10) find_sprites(dc_oam[engine], 128, sVisible);
    for (int p = 3; p >= 0; p--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(planes >> bg & 1) || (int)(REG16(engine, 8 + bg * 2) & 3) != p || (bg == 0 && has_3d)) continue;
            bool behind = priority_3d <= p && priority_3d < 4;
            bool maps = split && engine == 1 && bg == 2;
            draw_background(engine, bg, behind, DC_LAYER_BG0 + bg, maps ? split->map[0] : NULL);
            if (maps) draw_background(engine, bg, behind, DC_LAYER_MAP2, split->map[1]);
        }
        if (!(planes & 0x10)) continue;
        draw_sprites(engine, p, priority_3d < p, DC_LAYER_OBJ, NULL);
        for (int i = 0; split && i < 2; i++) {
            draw_sprites(engine, p, priority_3d < p, DC_LAYER_SPLIT_EFFECT + i, &split->sprites[engine][i][DC_SET_EFFECT]);
            draw_sprites(engine, p, priority_3d < p, DC_LAYER_SPLIT_OBJ + i, &split->sprites[engine][i][DC_SET_HUD]);
        }
    }
}

void gfx2d_init(void) {
    for (int k = 0; k < 64; k++) {
        int x = 0, y = 0;
        for (int i = 0; i < 3; i++) {
            y |= (k >> (i * 2) & 1) << i;
            x |= (k >> (i * 2 + 1) & 1) << i;
        }
        sTwidX[k] = x;
        sTwidY[k] = y;
    }
    for (int i = 0; i < SPRITE_TEXTURES; i++) sSprites[i].key = KEY_NONE;
    pvr_poly_cxt_t cxt;
    pvr_poly_cxt_col(&cxt, PVR_LIST_TR_POLY);
    cxt.gen.culling = PVR_CULLING_NONE;
    cxt.gen.fog_type = PVR_FOG_DISABLE;
    pvr_poly_compile(&sColorHdr, &cxt);
}

void gfx2d_draw(void) {
    u32 disp = REG32(0, 0);
    int show = dc_layout_select();
    sFrame++;
    sUsed[0] = sUsed[1] = 0;
    sBuffer[0] = pvr_vertbuf_tail(PVR_LIST_TR_POLY);
    sBuffer[1] = pvr_vertbuf_tail(PVR_LIST_PT_POLY);
    sDepth = DC_Z_2D;
    sDepthBehind = DEPTH_BEHIND;
    sKeptAt = 0;
    sLastHdr = NULL;
    if (show == DC_SHOW_BITMAP) {
        draw_bitmap();
    } else if (show == DC_SHOW_3D_ONLY) {
        fade_3d(true, false);
    } else {
        bool on = (disp >> 16 & 3) != 0;
        fade_3d(on && (disp & 0x108) == 0x108, true);
        fade_halves();
        /* In a race the lower screen comes last: the rainbow and the speed lines were on the upper one only. */
        bool race = dc_layout_is_race();
        if (race && on) draw_engine(0);
        if (REG32(1, 0) >> 16 & 3) draw_engine(1);
        if (!race && on) draw_engine(0);
    }
    pvr_vertbuf_written(PVR_LIST_TR_POLY, sUsed[0]);
    pvr_vertbuf_written(PVR_LIST_PT_POLY, sUsed[1]);
    collect_layers();
    collect_bitmap();
}

void gfx2d_forget(void) {
    for (int i = 0; i < SPRITE_TEXTURES; i++) forget_sprite(&sSprites[i]);
    for (int i = 0; i < 8; i++) {
        Layer *l = &sLayers[i >> 2][i & 3];
        if (l->valid && sFrame - l->used_frame < IDLE_FRAMES) l->cur ^= 1;
        l->valid = false;
    }
}
