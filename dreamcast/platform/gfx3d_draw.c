/* Drawing: polygon headers, vertex output, clipping, fog and background colour. */
#include "gfx3d.h"
#include <string.h>

static u32 sHdr[4];                 /* work space of update_header */

u32 gfx3d_list_full;

/* Polygons without room in their list are left out; video.c reports it. */
static inline bool no_room(const void *end) {
    if ((const u8 *)end <= ge.out->end) return false;
    gfx3d_list_full |= 1 << (ge.out - gfx_out);
    return true;
}

/* Finished headers. They stay valid from frame to frame until a texture is dropped. Entries are in
 * the order of first use, which is about the order of use in the next frame; sHdrIndex is a hash
 * table of entry numbers + 1. */
#define HI_PLTT 0x1fff
#define HI_LIST(i) ((i) >> 13 & 3)
#define HI_HIDDEN 0x8000
#define HI_SPECIAL 0x10000
#define HI_FRAME(n) ((n) << 17)
#define HDR_ATTR 0x1fc8f0           /* what the header depends on: not the polygon ID and the lights */
#define HDR_MAX 224
static GfxHdr sHdrCache[HDR_MAX] __attribute__((aligned(32)));
static u8 sHdrIndex[512];
static u32 sHdrCount, sHdrSerial;
static GfxHdr *sHdrNow;                   /* for the current state */
static GfxHdr *sHdrLast[GL_COUNT];        /* last header written to each list */
u32 gfx3d_hdr_serial = 1;

/* --- polygon state ----------------------------------------------------------------------------------- */

/* The coordinates count whole textures, so for an enlarged one only the size changes. Apart from update_header, which
 * has its place in hot_functions.txt. */
static u32 __attribute__((noinline, cold)) enlarged_mode2(u32 mode2, const GfxTex *tex) {
    pvr_poly_hdr_t h;
    h.mode2 = mode2;
    h.m2.u_size += tex->grow;
    h.m2.v_size += tex->grow;
    /* Half a step sharper than usual: far parts keep the detail that the original texture shows there. */
    if (tex->mipmaps) h.m2.mip_bias = PVR_MIPBIAS_0_50;
    return h.mode2;
}

static GfxTex *__attribute__((noinline)) update_header(void) {
    u32 attr = ge.attr, mode = (attr >> 4) & 3, alpha = (attr >> 16) & 31, cull = (attr >> 6) & 3;
    u32 fmt = (ge.teximage >> 26) & 7, gen = ge.teximage >> 30;
    GfxTex *tex = NULL;
    pvr_poly_hdr_t h;

    ge.hdr_dirty = false;
    /* Shadow volumes have no user in the game; alpha 0 (wire frame) neither. */
    ge.hidden = mode == 3 || alpha == 0 || cull == 0;
    if (ge.hidden) return NULL;
    if (fmt) tex = gfx3d_tex_get(ge.teximage, ge.pltt << (fmt == 2 ? 3 : 4));

    bool decal = mode == 1;
    u32 kind = tex && !decal ? tex->kind : TK_OPAQUE;
    /* Pages of the menus: cut-outs are blended, so that filtering gives them smooth edges. */
    u32 list = alpha < 31 || kind == TK_ALPHA || (gfx3d_menu && kind == TK_CUTOUT) ? GL_TR : kind == TK_CUTOUT ? GL_PT : GL_OP;
    static const u8 pvr_list[GL_COUNT] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };

    ge.out = &gfx_out[list];
    ge.alpha = (alpha * 255 / 31) << 24;
    ge.special = mode == 2 || gen >= 2;

    memset(&h, 0, sizeof h);
    h.m0.hdr_type = PVR_HDR_POLY;
    h.m0.list_type = pvr_list[list];
    h.m0.auto_strip_len = true;
    h.m0.strip_len = PVR_STRIP_LEN_6;
    h.m0.gouraud = true;
    h.m0.txr_en = tex != NULL;
    h.m0.oargb_en = tex && mode == 2;

    h.m1.txr_en = tex != NULL;
    h.m1.depth_write_dis = list == GL_TR && !(attr & 0x800);
    h.m1.culling = cull == 3 ? PVR_CULLING_NONE : cull == 2 ? PVR_CULLING_CW : PVR_CULLING_CCW;
    /* The punch-through pass of the PVR needs "greater or equal". */
    h.m1.depth_cmp = list == GL_PT || (attr & 0x4000) ? PVR_DEPTHCMP_GEQUAL : PVR_DEPTHCMP_GREATER;

    h.m2.fog_type = (attr & 0x8000) && (R_DISP3DCNT & 0xc0) == 0x80 ? PVR_FOG_TABLE : PVR_FOG_DISABLE;
    h.m2.alpha = list != GL_OP;
    h.m2.blend_src = list == GL_OP ? PVR_BLEND_ONE : PVR_BLEND_SRCALPHA;
    h.m2.blend_dst = list == GL_OP ? PVR_BLEND_ZERO : PVR_BLEND_INVSRCALPHA;
    if (tex) {
        h.m2.shading = decal ? PVR_TXRENV_DECAL : PVR_TXRENV_MODULATEALPHA;
        h.m2.txralpha_dis = list == GL_OP && !decal;
        h.m2.filter_mode = PVR_FILTER_BILINEAR;
        h.m2.u_size = (ge.teximage >> 20) & 7;
        h.m2.v_size = (ge.teximage >> 23) & 7;
        h.m2.u_clamp = !(ge.teximage & 0x10000);
        h.m2.v_clamp = !(ge.teximage & 0x20000);
        h.m2.u_flip = (ge.teximage & 0x50000) == 0x50000;
        h.m2.v_flip = (ge.teximage & 0xa0000) == 0xa0000;
        h.mode3 = tex->mode3;
        if (tex->grow) h.mode2 = enlarged_mode2(h.mode2, tex);
    }
    sHdr[0] = h.cmd; sHdr[1] = h.mode1; sHdr[2] = h.mode2; sHdr[3] = h.mode3;
    return tex;
}

/* Texture coordinates come in 1/16 texel. */
static inline float uv_scale(u32 size) {
    static const float inverse[8] = { 1.0f / 128, 1.0f / 256, 1.0f / 512, 1.0f / 1024, 1.0f / 2048, 1.0f / 4096,
                                      1.0f / 8192, 1.0f / 16384 };
    return inverse[size & 7];
}

static void __attribute__((noinline)) update_uv_matrix(void) {
    float iw = uv_scale(ge.teximage >> 20), ih = uv_scale(ge.teximage >> 23);
    ge.uv[0] = ge.tex[0][0] * iw; ge.uv[1] = ge.tex[1][0] * iw;
    ge.uv[2] = (ge.tex[2][0] + ge.tex[3][0]) * iw;
    ge.uv[3] = ge.tex[0][1] * ih; ge.uv[4] = ge.tex[1][1] * ih;
    ge.uv[5] = (ge.tex[2][1] + ge.tex[3][1]) * ih;
}

static GfxHdr *__attribute__((noinline)) new_header(u32 hash, u32 attr) {
    static GfxHdr once[2];
    static u32 turn;
    GfxTex *tex = update_header();      /* may drop another texture */
    GfxHdr *e = &once[turn ^= 1];     /* never the one that was used last */
    /* Without texture memory the next use must try again. */
    if (tex || ge.hidden || !(ge.teximage >> 26 & 7)) {
        if (sHdrCount == HDR_MAX) gfx3d_hdr_serial++;       /* gfx3d_run.c keeps pointers */
        if (sHdrSerial != gfx3d_hdr_serial) {
            memset(sHdrIndex, 0, sizeof sHdrIndex);
            memset(sHdrLast, 0, sizeof sHdrLast);
            sHdrSerial = gfx3d_hdr_serial;
            sHdrCount = 0;
        }
        while (sHdrIndex[hash]) hash = (hash + 1) % sizeof sHdrIndex;
        e = &sHdrCache[sHdrCount++];
        sHdrIndex[hash] = (u8)sHdrCount;
    } else {
        memset(sHdrLast, 0, sizeof sHdrLast);
    }
    e->tex = tex;
    e->teximage = ge.teximage; e->attr = attr;
    e->info = ge.pltt | (ge.hidden ? HI_HIDDEN : (u32)(ge.out - gfx_out) << 13) | (ge.special ? HI_SPECIAL : 0)
              | HI_FRAME(dc_frame_number);
    memcpy(e->hdr, sHdr, sizeof sHdr);
    return e;
}

static void find_header(void) {
    u32 attr = (ge.attr & HDR_ATTR) | (u32)(R_DISP3DCNT & 0xc0) << 24 | (u32)gfx3d_menu << 22;
    u32 hash = ((ge.teximage ^ ge.pltt << 18) * 0x9e3779b1u + attr * 0x85ebca77u) >> 23, i;
    GfxHdr *e;
    if (sHdrSerial == gfx3d_hdr_serial)
        for (u32 at = hash; (i = sHdrIndex[at]); at = (at + 1) % sizeof sHdrIndex) {
            e = &sHdrCache[i - 1];
            if (e->teximage == ge.teximage && e->attr == attr && !((e->info ^ ge.pltt) & HI_PLTT)) goto found;
        }
    e = new_header(hash, attr);
found:
    sHdrNow = e;
    i = e->info;
    ge.hdr_dirty = false;
    ge.hidden = (i & HI_HIDDEN) != 0;
    ge.special = (i & HI_SPECIAL) != 0;
    ge.alpha = ((attr >> 16 & 31) * 255 / 31) << 24;
    ge.out = &gfx_out[HI_LIST(i)];
    ge.uv[0] = uv_scale(ge.teximage >> 20); ge.uv[4] = uv_scale(ge.teximage >> 23);
    ge.uv[1] = ge.uv[2] = ge.uv[3] = ge.uv[5] = 0.0f;
    ge.uv_dirty = ge.teximage >> 30 == 1;
}

/* Tiles for the 3D polygons. Each list needs the command for the tiles once it has polygons. */
static u32 sRows, sRowsOf[GL_COUNT];        /* first | last << 8 | 1 << 16, 0: no limit */

void gfx3d_clip_rows(int first, int end) {
    u32 rows = first > 0 || end < 16 ? (u32)first | (u32)(end - 1) << 8 | 1 << 16 : 0;
    if (rows == sRows) return;
    sRows = rows;
    memset(sHdrLast, 0, sizeof sHdrLast);
}

static void __attribute__((noinline)) put_rows(u32 list) {
    u32 *d = (u32 *)ge.out->p;
    sRowsOf[list] = sRows;
    memset(d, 0, 32);
    d[0] = PVR_CMD_USERCLIP;
    d[5] = sRows & 0xff; d[6] = 640 / 32 - 1; d[7] = sRows >> 8 & 0xff;
    ge.out->p += 32;
}

void gfx3d_put_header(GfxHdr *e) {
    u32 info = e->info, list = HI_LIST(info);
    GfxHdr **last = &sHdrLast[list];
    ge.out = &gfx_out[list];
    if (*last == e) return;
    if ((info ^ HI_FRAME(dc_frame_number)) >> 17) {     /* first use in this frame */
        e->info = (info & (HI_FRAME(1) - 1)) | HI_FRAME(dc_frame_number);
        if (e->tex) e->tex->last_used = dc_frame_number;
    }
    if (sRows && sRowsOf[list] != sRows && !no_room(ge.out->p + 64)) put_rows(list);
    if (*last) {
        const u32 *a = (*last)->hdr, *b = e->hdr;
        if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3]) return;
    }
    if (no_room(ge.out->p + 32)) { ge.hidden = true; ge.hdr_dirty = true; return; }
    *last = e;
    u32 *d = (u32 *)ge.out->p;
    arch_dcache_alloc_line_with_value(d, e->hdr[0] | (sRows ? PVR_USERCLIP_INSIDE << 16 : 0));
    d[1] = e->hdr[1]; d[2] = e->hdr[2]; d[3] = e->hdr[3];
    d[4] = d[5] = d[6] = d[7] = 0;
    ge.out->p += 32;
}

static void put_header(void) {
    if (ge.hdr_dirty) find_header();
    if (ge.uv_dirty) { ge.uv_dirty = false; if (ge.teximage >> 30 == 1) update_uv_matrix(); }
    if (!ge.hidden) gfx3d_put_header(sHdrNow);
}

GfxHdr *gfx3d_find_header(void) {
    find_header();
    if (ge.uv_dirty) update_uv_matrix();
    ge.uv_dirty = false;
    return sHdrNow;
}

bool gfx3d_hdr_lasts(const GfxHdr *e) { return e >= sHdrCache && e < sHdrCache + HDR_MAX; }
u32 gfx3d_hdr_key(void) { return gfx3d_hdr_serial << 2 | (R_DISP3DCNT >> 6 & 3); }

void gfx3d_begin_prim(void) {
    if (!dc_frame_open) dc_frame_begin();
    if (ge.attr != ge.attr_next) { ge.attr = ge.attr_next; ge.hdr_dirty = true; }
    put_header();
}

/* --- vertex output ----------------------------------------------------------------------------------- */


static inline void put_vertex(OutVert *d, u32 flags, float x, float y, float z, float u, float v, u32 argb, u32 oargb) {
    arch_dcache_alloc_line_with_value(d, flags);
    d->x = x; d->y = y; d->z = z; d->u = u; d->v = v; d->argb = argb; d->oargb = oargb;
}

static inline void project(OutVert *d, u32 flags, const GVert *g) {
    float iw = ge_recip(g->w);
    put_vertex(d, flags, g->x * iw, g->y * iw, iw * GFX_ZSCALE, g->u, g->v, g->argb, g->oargb);
}

/* Which planes a vertex lies outside of. The low bits are exact (the polygon is invisible when all
 * vertices share one), the high bits ask for clipping. */
enum {
    /* The same bits as in gfx3d_vtx.s. */
    OC_NEAR = 0x20, OC_FAR = 0x10, OC_L = 8, OC_R = 4, OC_T = 2, OC_B = 1,
    OC_LATERAL = OC_L | OC_R | OC_T | OC_B, OC_ALL = 0x3f,
    CC_L = 0x800, CC_R = 0x400, CC_T = 0x200, CC_B = 0x100,
    CC_LATERAL = CC_L | CC_R | CC_T | CC_B,
    OC_CLIP = OC_NEAR | OC_FAR | CC_LATERAL
};
#define MIN_W (1.0f / 4096.0f)

static u32 outcode(const GVert *g) {
    u32 c = 0;
    if (g->z <= 0.0f || g->w < MIN_W) c |= OC_NEAR;
    if (g->z > 2.0f * g->w) c |= OC_FAR;
    if (g->x < ge.lim[0] * g->w) { c |= OC_L; if (g->x < ge.cut[0] * g->w) c |= CC_L; }
    if (g->x > ge.lim[1] * g->w) { c |= OC_R; if (g->x > ge.cut[1] * g->w) c |= CC_R; }
    if (g->y < ge.lim[2] * g->w) { c |= OC_T; if (g->y < ge.cut[2] * g->w) c |= CC_T; }
    if (g->y > ge.lim[3] * g->w) { c |= OC_B; if (g->y > ge.cut[3] * g->w) c |= CC_B; }
    return c;
}

static u32 mix_color(u32 a, u32 b, float t) {
    int k = (int)(t * 256.0f);
    u32 r = 0;
    for (int s = 0; s < 32; s += 8) {
        int x = (a >> s) & 0xff, y = (b >> s) & 0xff;
        r |= (u32)(x + (((y - x) * k) >> 8)) << s;
    }
    return r;
}

static float plane_distance(const GVert *g, u32 plane) {
    switch (plane) {
    case 0: return g->z - 1e-6f;
    case 1: return g->w - MIN_W;
    case 2: return 2.0f * g->w - g->z;
    case 3: return g->x - ge.cut[0] * g->w;
    case 4: return ge.cut[1] * g->w - g->x;
    case 5: return g->y - ge.cut[2] * g->w;
    default: return ge.cut[3] * g->w - g->y;
    }
}

/* Clips one triangle and writes what is left of it. */
static void clip_triangle(const GVert *a, const GVert *b, const GVert *c, u32 codes) {
    static const u16 plane_code[7] = { OC_NEAR, OC_NEAR, OC_FAR, CC_L, CC_R, CC_T, CC_B };
    GVert made[14], *next = made;           /* two for each plane */
    const GVert *list[2][12], **in = list[0], **out = list[1];
    u32 n = 3;

    in[0] = a; in[1] = b; in[2] = c;
    for (u32 i = 0; i < 7; i++) {
        if (i == 2 && codes & OC_NEAR) {
            /* A vertex behind the eye makes the codes of the side planes meaningless. Now all are in front. */
            u32 all = OC_ALL;
            codes = 0;
            for (u32 k = 0; k < n; k++) { u32 x = outcode(in[k]); codes |= x; all &= x; }
            if (all & ~OC_NEAR) return;
        }
        if (!(codes & plane_code[i])) continue;
        u32 m = 0;
        const GVert *p = in[n - 1];
        float dp = plane_distance(p, i);
        for (u32 k = 0; k < n; k++) {
            const GVert *q = in[k];
            float dq = plane_distance(q, i);
            if ((dp >= 0.0f) != (dq >= 0.0f)) {
                float t = dp / (dp - dq);
                GVert *o = next++;
                o->x = p->x + (q->x - p->x) * t; o->y = p->y + (q->y - p->y) * t;
                o->w = p->w + (q->w - p->w) * t; o->z = p->z + (q->z - p->z) * t;
                o->u = p->u + (q->u - p->u) * t; o->v = p->v + (q->v - p->v) * t;
                o->argb = p->argb == q->argb ? p->argb : mix_color(p->argb, q->argb, t);
                o->oargb = p->oargb == q->oargb ? p->oargb : mix_color(p->oargb, q->oargb, t);
                out[m++] = o;
            }
            if (dq >= 0.0f) out[m++] = q;
            p = q; dp = dq;
        }
        const GVert **t = in; in = out; out = t;
        n = m;
        if (n < 3) return;
    }

    OutVert *d = (OutVert *)ge.out->p;
    if (no_room(d + n)) return;
    /* A convex polygon as a strip: 0, 1, n-1, 2, n-2, ... */
    u32 lo = 1, hi = n - 1;
    project(d++, PVR_CMD_VERTEX, in[0]);
    for (u32 k = 1; k < n; k++) {
        const GVert *g = k & 1 ? in[lo++] : in[hi--];
        project(d++, k == n - 1 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX, g);
    }
    ge.out->p = (u8 *)d;
    ge.poly_count++;
    ge.vtx_count += n;
}

/* --- immediate pipeline -------------------------------------------------------------------------------- */

static struct {
    GVert v[4];
    u32 code[4];
    u32 n;              /* vertices since BEGIN (strips) or in the current polygon */
    OutVert *last;      /* last vertex of an open output strip */
} im;

static void close_run(void) {
    if (im.last) im.last->flags = PVR_CMD_VERTEX_EOL;
    im.last = NULL;
}

/* Triangle a, b, c of a strip; odd ones have the opposite winding. */
static void strip_triangle(u32 a, u32 b, u32 c, bool odd) {
    u32 any = im.code[a] | im.code[b] | im.code[c];
    if (im.code[a] & im.code[b] & im.code[c] & 0xff) { close_run(); return; }
    if ((any & OC_FAR) && !(ge.attr & 0x1000)) { close_run(); return; }
    if (any & OC_CLIP) {
        close_run();
        if (odd) clip_triangle(&im.v[b], &im.v[a], &im.v[c], any);
        else clip_triangle(&im.v[a], &im.v[b], &im.v[c], any);
        return;
    }
    OutVert *d = (OutVert *)ge.out->p;
    if (no_room(d + 4)) { close_run(); return; }
    if (!im.last) {
        if (odd) project(d++, PVR_CMD_VERTEX, &im.v[a]);    /* empty triangle to flip the winding */
        project(d++, PVR_CMD_VERTEX, &im.v[a]);
        project(d++, PVR_CMD_VERTEX, &im.v[b]);
        ge.vtx_count += 2;
    }
    project(d, PVR_CMD_VERTEX, &im.v[c]);
    im.last = d++;
    ge.out->p = (u8 *)d;
    ge.vtx_count++;
    ge.poly_count++;
}

/* Table entry of the toon/highlight colours for a vertex colour. */
static void shade_special(GVert *g, u32 rgb) {
    u32 r = (rgb >> 16) & 0xff, c = ((const vu16 *)&dc_reg[0x380])[r >> 3];
    u32 t = (c & 31) << 19 | ((c >> 5) & 31) << 11 | ((c >> 10) & 31) << 3;
    t |= (t >> 5) & 0x070707;
    if (R_DISP3DCNT & 2) {
        g->argb = r << 16 | r << 8 | r | ge.alpha;
        g->oargb = t;
    } else {
        g->argb = t | ge.alpha;
    }
}

/* Environment mapping: adds what the normal or the position gives to the coordinates. */
static void map_environment(float *s, float *t, float x, float y, float z) {
    float a = x * (1.0f / 4096.0f), b = y * (1.0f / 4096.0f), c = z * (1.0f / 4096.0f);
    if (ge.teximage >> 30 == 2) {
        a = (float)((s32)(ge.normal << 22) >> 22) * (1.0f / 512.0f);
        b = (float)((s32)(ge.normal << 12) >> 22) * (1.0f / 512.0f);
        c = (float)((s32)(ge.normal << 2) >> 22) * (1.0f / 512.0f);
    }
    *s += a * ge.tex[0][0] + b * ge.tex[1][0] + c * ge.tex[2][0];
    *t += a * ge.tex[0][1] + b * ge.tex[1][1] + c * ge.tex[2][1];
}

static void push(float x, float y, float z, s16 s, s16 t, u32 rgb) {
    u32 i = ge.prim >= 2 ? im.n & 3 : im.n;
    GVert *g = &im.v[i];
    float fs = s, ft = t, fx = x, fy = y, fz = z, fw = 1.0f;

    ge_ftrv(&fx, &fy, &fz, &fw);
    g->x = fx; g->y = fy; g->w = fz; g->z = fw;
    g->argb = rgb | ge.alpha;
    g->oargb = 0;
    if (ge.special) {
        if (ge.teximage >> 30 >= 2) map_environment(&fs, &ft, x, y, z);
        if (((ge.attr >> 4) & 3) == 2) shade_special(g, rgb);
    }
    g->u = fs * ge.uv[0] + ft * ge.uv[1] + ge.uv[2];
    g->v = fs * ge.uv[3] + ft * ge.uv[4] + ge.uv[5];
    im.code[i] = outcode(g);
    im.n++;

    if (ge.prim >= 2) {     /* a quad strip covers the same surface as a triangle strip */
        if (im.n >= 3) strip_triangle((i - 2) & 3, (i - 1) & 3, i, im.n & 1 ? false : true);
    } else if (im.n == (ge.prim == 0 ? 3u : 4u)) {
        if (ge.hdr_dirty) { put_header(); if (ge.hidden) { im.n = 0; return; } }
        strip_triangle(0, 1, ge.prim == 0 ? 2 : 3, false);
        if (ge.prim == 1) strip_triangle(1, 3, 2, true);
        close_run();
        im.n = 0;
    }
}

void gfx3d_imm_begin(u32 type) {
    if (ge.prim >= 0) gfx3d_imm_end();
    gfx3d_begin_prim();
    ge_load_clip();
    ge.prim = (s32)type;
    im.n = 0;
    im.last = NULL;
}

void gfx3d_imm_vertex(void) {
    if (!ge.hidden) push(ge.vx, ge.vy, ge.vz, ge.s, ge.t, ge.color);
}

void gfx3d_imm_verts(const DlVert *v, u32 n) {
    u32 rgb = ge.color;
    if (ge.hidden || !n) return;
    if (ge.clip_dirty) ge_load_clip();
    for (; n; n--, v++) {
        if (v->col & DLV_LIT) { ge.normal = v->col; rgb = ge_light(v->col); }
        else if (!(v->col & DLV_KEEP)) rgb = v->col;
        push(v->x, v->y, v->z, v->s, v->t, rgb);
    }
    ge.color = rgb;
}

void gfx3d_imm_end(void) {
    close_run();
    ge.prim = -1;
    ge_update_counters();
}

/* --- compiled strips ------------------------------------------------------------------------------------- */

VtxRun gfx3d_vtx __attribute__((aligned(32))) = { .zs = GFX_ZSCALE, .mask = OC_ALL };

/* gfx3d_vtx.s */
int vtx_run_test(VtxRun *r);
int vtx_run_test_tab(VtxRun *r);

/* The edges of the view volume in vertex coordinates: left, right, top, bottom, near, far, and the
 * plane w = 0. The second half are the absolute values for the size of a box. */
typedef struct { float p[4], a[4]; } Plane3d;
static Plane3d sPlane[7];
static GfxRange sLimits __attribute__((aligned(32)));

/* gfx3d_vtx.s */
u32 batch_sphere(const float *center, const void *limits);
int batch_box(const float *box, const Plane3d *planes, float *low);

static void __attribute__((noinline)) update_planes(void) {
    for (int r = 0; r < 4; r++) {
        float x = ge.clip[r][0], y = ge.clip[r][1], w = ge.clip[r][2], z = ge.clip[r][3];
        float p[7] = { x - ge.lim[0] * w, ge.lim[1] * w - x, y - ge.lim[2] * w, ge.lim[3] * w - y,
                       z, w + w - z, w };
        for (int i = 0; i < 7; i++) {
            sPlane[i].p[r] = p[i];
            sPlane[i].a[r] = r < 3 ? __builtin_fabsf(p[i]) : 0.0f;
        }
    }
    for (int i = 0; i < 6; i++) {
        const float *a = sPlane[i].a;
        float q = fipr_magnitude_sqr(a[0], a[1], a[2], 1e-20f);
        sLimits.size[i] = q * frsqrt(q) * 1.0001f;
    }
    memcpy(sLimits.lim, ge.lim, sizeof sLimits.lim);
    ge.planes_dirty = false;
}

static u32 __attribute__((noinline)) classify_box(const float *box) {
    float low[7];       /* smallest distance of the box from each plane */
    if (!batch_box(box, sPlane, low)) return BOX_OUTSIDE;
    if (low[4] <= 0.0f || low[5] <= 0.0f) return BOX_CLIP;
    /* How far beyond the edges the picture still needs no clipping. */
    for (int i = 0; i < 4; i++) {
        if (low[i] > 0.0f) continue;
        float beyond = i & 1 ? ge.cut[i] - ge.lim[i] : ge.lim[i] - ge.cut[i];
        if (low[i] + beyond * low[6] <= 0.0f) return BOX_CLIP;
    }
    return BOX_INSIDE;
}

/* Most batches are settled by the sphere. */
static inline u32 classify(const DlBatch *b) {
    if (ge.planes_dirty) update_planes();
    u32 kind = batch_sphere(b->center, &sLimits);
    return kind < 2 ? kind : classify_box(b->center);
}

void gfx3d_set_range(GfxRange *r, float grow) {
    float a = ge.lim[0], b = ge.lim[1], c = ge.lim[2], d = ge.lim[3];
    r->lim[0] = a; r->lim[1] = b; r->lim[2] = c; r->lim[3] = d;
    a = ge.size[0] * grow; b = ge.size[1] * grow; c = ge.size[2] * grow;
    r->size[0] = a; r->size[1] = b; r->size[2] = c;
    a = ge.size[3] * grow; b = ge.size[4] * grow; c = ge.size[5] * grow;
    r->size[3] = a; r->size[4] = b; r->size[5] = c;
}

u32 gfx3d_classify(const float *box, const GfxRange *r) {
    u32 kind = batch_sphere(box, r);
    if (kind < 2) return kind;
    if (ge.planes_dirty) update_planes();
    return classify_box(box);
}

/* Colour of a DlVert.col word, 0x00rrggbb. */
static inline u32 resolve_color(u32 tag) {
    return tag & DLV_LIT ? ge_light(tag) : tag & DLV_KEEP ? ge.color : tag & 0xffffff;
}

/* A batch through the immediate pipeline, which knows all kinds of texture coordinates. */
static void __attribute__((noinline)) batch_special(const DlVert *v, const DlVert *end, const u32 *tags, const u32 *colors) {
    s32 prim = ge.prim;
    ge.prim = 2;
    im.n = 0;
    im.last = NULL;
    for (; v < end; v++) {
        u32 rgb = v->col & 0xffffff;
        if (tags) {
            if (tags[rgb] & DLV_LIT) ge.normal = tags[rgb];
            rgb = colors[rgb] & 0xffffff;
        }
        push(v->x, v->y, v->z, v->s, v->t, rgb);
        if (v->col & DLV_END) { close_run(); im.n = 0; }
    }
    ge.prim = prim;
}

/* Other texture matrices: the loops wrote s and t. */
static void finish_uv(OutVert *d, const OutVert *end) {
    float a = ge.uv[0], b = ge.uv[1], c = ge.uv[2], e = ge.uv[3], f = ge.uv[4], g = ge.uv[5];
    for (; d < end; d++) {
        float s = d->u, t = d->v;
        __builtin_prefetch(d + 2);
        d->u = s * a + t * b + c;
        d->v = s * e + t * f + g;
    }
}

/* The texture matrix of most materials only scales, which the loops can do. */
static inline bool full_matrix(void) {
    return ge.uv[1] != 0.0f || ge.uv[2] != 0.0f || ge.uv[3] != 0.0f || ge.uv[5] != 0.0f;
}

/* --- transformed vertices that are assembled afterwards --- */
typedef struct { float w, z; u32 code, fill; } VtxExtra;
typedef struct {
    const DlVert *v, *end;
    OutVert *d;
    VtxExtra *e;
    const u32 *argb;            /* one for each vertex */
    float us, vs, zs;
    float lim[4];
    u32 any;                    /* codes of all vertices since gather_begin */
} VtxGather;
/* gfx3d_vtx.s. scatter: d and e stay where they are, DlVert.col is the place of the vertex * 32. */
void vtx_gather(VtxGather *g);
void vtx_scatter(VtxGather *g);

static OutVert sStage[DL_GATHER_MAX] __attribute__((aligned(32)));
static VtxExtra sExtra[DL_GATHER_MAX] __attribute__((aligned(32)));
static u32 sArgb[DL_GATHER_MAX] __attribute__((aligned(32)));
static VtxGather sGather;

static void gather_begin(OutVert *d) {
    bool matrix = full_matrix();
    sGather.d = d;
    sGather.e = sExtra;
    sGather.any = 0;
    sGather.us = matrix ? 1.0f : ge.uv[0];
    sGather.vs = matrix ? 1.0f : ge.uv[4];
    sGather.zs = GFX_ZSCALE;
    memcpy(sGather.lim, ge.lim, sizeof sGather.lim);
}

/* Adds the codes of the edges that the hardware does not clip at. Returns all codes or-ed. */
static u32 finish_codes(const OutVert *s, u32 n) {
    u32 any = sGather.any;
    if (!(any & (OC_NEAR | OC_LATERAL))) return any;
    float l = ge.cut[0], r = ge.cut[1], t = ge.cut[2], b = ge.cut[3];
    for (VtxExtra *e = sExtra, *end = sExtra + n; e < end; e++, s++) {
        u32 c = e->code;
        if (!(c & (OC_NEAR | OC_LATERAL))) continue;
        float x = s->x, y = s->y;
        if (c & OC_NEAR) {          /* the clipper tests all planes */
            if (e->w >= 0.0f) continue;
            /* The division was by |w|: behind the eye the edges are mirrored. */
            c &= ~OC_LATERAL;
            if (x < -ge.lim[0]) c |= OC_L;
            if (x > -ge.lim[1]) c |= OC_R;
            if (y < -ge.lim[2]) c |= OC_T;
            if (y > -ge.lim[3]) c |= OC_B;
        } else {
            u32 cut = 0;
            if (x < l) cut = CC_L;
            if (x > r) cut = CC_R;
            if (y < t) cut |= CC_T;
            if (y > b) cut |= CC_B;
            if (!cut) continue;
            c |= cut;
            any |= c;
        }
        e->code = c;
    }
    return any;
}

static inline void copy_vertex(OutVert *d, u32 flags, const OutVert *s) {
    const u32 *p = (const u32 *)s;
    u32 *q = (u32 *)d, a, b, c;
    arch_dcache_alloc_line_with_value(q, flags);
    a = p[1]; b = p[2]; c = p[3]; q[1] = a; q[2] = b; q[3] = c;
    a = p[4]; b = p[5]; c = p[6]; q[4] = a; q[5] = b; q[6] = c;
    q[7] = p[7];
}

/* Back to coordinates before the division, for the clipper. */
static void unproject(GVert *g, const OutVert *s, const VtxExtra *e) {
    float w = __builtin_fabsf(e->w);
    g->x = s->x * w; g->y = s->y * w; g->w = e->w; g->z = e->z;
    g->u = s->u; g->v = s->v;
    g->argb = s->argb; g->oargb = s->oargb;
}

/* Clips and writes one triangle of the stage. */
static void __attribute__((noinline)) cut_triangle(const OutVert *s, u32 a, u32 b, u32 c, u32 any) {
    GVert g[3];
    unproject(&g[0], &s[a], &sExtra[a]);
    unproject(&g[1], &s[b], &sExtra[b]);
    unproject(&g[2], &s[c], &sExtra[c]);
    clip_triangle(&g[0], &g[1], &g[2], any);
}

/* What to do with a polygon. */
enum { POLY_DROP, POLY_DRAW, POLY_CUT };
static inline u32 judge(u32 any, u32 all) {
    if (all & OC_ALL) return POLY_DROP;
    if (!(any & OC_CLIP)) return POLY_DRAW;
    return any & OC_FAR && !(ge.attr & 0x1000) ? POLY_DROP : POLY_CUT;
}

/* Writes the strip of the vertices first..end - 1, leaving out and clipping triangles. */
static void assemble_strip(const OutVert *s, u32 first, u32 end) {
    OutVert *last = NULL;
    for (u32 c = first + 2; c < end; c++) {
        u32 a = c - 2, b = c - 1, x = sExtra[a].code, y = sExtra[b].code, z = sExtra[c].code;
        u32 what = judge(x | y | z, x & y & z);
        if (what != POLY_DRAW) {
            if (last) last->flags = PVR_CMD_VERTEX_EOL;
            last = NULL;
            if (what == POLY_CUT) {
                if ((c ^ first) & 1) cut_triangle(s, b, a, c, x | y | z);
                else cut_triangle(s, a, b, c, x | y | z);
            }
            continue;
        }
        OutVert *d = (OutVert *)ge.out->p;
        if (no_room(d + 4)) break;
        if (!last) {
            if ((c ^ first) & 1) copy_vertex(d++, PVR_CMD_VERTEX, &s[a]);     /* empty triangle to flip the winding */
            copy_vertex(d++, PVR_CMD_VERTEX, &s[a]);
            copy_vertex(d++, PVR_CMD_VERTEX, &s[b]);
            ge.vtx_count += 2;
        }
        copy_vertex(d, PVR_CMD_VERTEX, &s[c]);
        last = d++;
        ge.out->p = (u8 *)d;
        ge.vtx_count++;
        ge.poly_count++;
    }
    if (last) last->flags = PVR_CMD_VERTEX_EOL;
}

/* Separate triangles or quads. */
static void assemble_polygons(const OutVert *s, u32 n, u32 corners) {
    for (u32 i = 0; i + corners <= n; i += corners, s += corners) {
        const VtxExtra *e = &sExtra[i];
        u32 any = e[0].code | e[1].code | e[2].code, all = e[0].code & e[1].code & e[2].code;
        if (corners == 4) { any |= e[3].code; all &= e[3].code; }
        u32 what = judge(any, all);
        if (what == POLY_DROP && corners == 4 && !(all & OC_ALL)) what = POLY_CUT;
        if (what == POLY_DROP) continue;
        if (what == POLY_CUT) {     /* each half on its own */
            static const u8 half[2][3] = { { 0, 1, 3 }, { 3, 1, 2 } };
            for (u32 h = 0; h < corners - 2; h++) {
                u32 a = half[h][0], b = half[h][1], c = corners == 3 ? 2 : half[h][2];
                u32 any3 = e[a].code | e[b].code | e[c].code, all3 = e[a].code & e[b].code & e[c].code;
                u32 what3 = judge(any3, all3);
                if (what3 == POLY_DROP) continue;
                cut_triangle(s - i, i + a, i + b, i + c, any3);
            }
            continue;
        }
        OutVert *d = (OutVert *)ge.out->p;
        if (no_room(d + 4)) return;
        copy_vertex(d++, PVR_CMD_VERTEX, &s[0]);
        copy_vertex(d++, PVR_CMD_VERTEX, &s[1]);
        if (corners == 4) copy_vertex(d++, PVR_CMD_VERTEX, &s[3]);
        copy_vertex(d++, PVR_CMD_VERTEX_EOL, &s[2]);
        ge.out->p = (u8 *)d;
        ge.vtx_count += corners;
        ge.poly_count += corners - 2;
    }
}

/* A strip of a batch that crosses an edge. */
static void __attribute__((noinline)) strip_clip(const DlVert *v, const DlVert *end, const u32 *colors) {
    u32 n = (u32)(end - v);
    for (u32 i = 0; i < n; i++) sArgb[i] = colors ? colors[v[i].col & 0xffff] : (v[i].col & 0xffffff) | ge.alpha;
    gather_begin(sStage);
    sGather.v = v;
    sGather.end = end;
    sGather.argb = sArgb;
    vtx_gather(&sGather);
    if (full_matrix()) finish_uv(sStage, sStage + n);
    finish_codes(sStage, n);
    assemble_strip(sStage, 0, n);
}

/* --- primitives with matrix changes between their vertices --- */

/* What the loops leave out, for a skin. */
static void __attribute__((noinline)) finish_special(OutVert *out, const DlVert *v, u32 n, const u32 *tags, u32 last) {
    const DlVert *first = v;
    for (u32 i = 0; i < n; i++, v++) {
        OutVert *d = (OutVert *)((u8 *)out + v->col);
        float s = v->s, t = v->t;
        if (tags[i] & DLV_LIT) ge.normal = tags[i];
        else if (tags[i] & DLV_KEEP && tags[i] & DL_LOOSE) {
            ge.normal = ((const DlLoose *)(tags + n))[tags[i] & (DL_LOOSE_MAX - 1)].tag;
        } else if (tags[i] & DLV_KEEP) {    /* the normal belongs to the colour */
            u32 k = 0;
            while (k < n && first[k].col != (tags[i] & 0xffff) * 32) k++;
            if (k < n && tags[k] & DLV_LIT) ge.normal = tags[k];
        }
        if (ge.teximage >> 30 >= 2) map_environment(&s, &t, v->x, v->y, v->z);
        d->u = s * ge.uv[0] + t * ge.uv[1] + ge.uv[2];
        d->v = s * ge.uv[3] + t * ge.uv[4] + ge.uv[5];
        if (v->col == last) ge.color = d->argb & 0xffffff;
        if ((ge.attr >> 4 & 3) == 2) {
            GVert g = { .argb = d->argb };
            shade_special(&g, d->argb);
            d->argb = g.argb; d->oargb = g.oargb;
        }
    }
}

static struct { OutVert *out; } sSkin;

u32 *gfx3d_skin_begin(u32 n) {
    sSkin.out = (OutVert *)ge.out->p;
    if ((u8 *)(sSkin.out + n) > ge.out->end) sSkin.out = sStage;
    gather_begin(sSkin.out);
    return sArgb;
}

void gfx3d_skin_group(const DlVert *v, u32 n) {
    if (!n) return;
    sGather.v = v;
    sGather.end = v + n;
    sGather.argb = sArgb;
    vtx_scatter(&sGather);
}

u32 gfx3d_loose[DL_LOOSE_MAX];

void gfx3d_skin_keep(const DlVert *v, const u32 *tags, u32 n) {
    for (u32 i = 0; i < n; i++)
        if ((tags[i] & (DLV_KEEP | DLV_LIT)) == DLV_KEEP)
            sSkin.out[v[i].col / 32].argb = tags[i] & DL_LOOSE ? gfx3d_loose[tags[i] & (DL_LOOSE_MAX - 1)] : sSkin.out[tags[i] & 0xffff].argb;
}

void gfx3d_skin_end(const u32 *strip, u32 count, u32 n) {
    const u32 *strips_end = strip + count;
    OutVert *out = sSkin.out;
    if (!ge.special) ge.color = out[n - 1].argb & 0xffffff;
    if (full_matrix() && !ge.special) finish_uv(out, out + n);
    u32 any = finish_codes(out, n);
    if (!(any & OC_CLIP) && out != sStage) {    /* visible, or a bit over the edges */
        OutVert *d = out;
        for (; strip < strips_end; strip++) {
            d += *strip;
            d[-1].flags = PVR_CMD_VERTEX_EOL;
        }
        ge.out->p = (u8 *)d;
        ge.vtx_count += n;
        ge.poly_count += n - 2 * count;
    } else {
        if (out != sStage) memcpy(sStage, out, n * sizeof *out);
        for (u32 at = 0; strip < strips_end; at += *strip++) assemble_strip(sStage, at, at + *strip);
    }
}

void gfx3d_skin(const DlSkin *s, const DlVert *v, const u32 *dl) {
    const DlGroup *g = (const DlGroup *)(s + 1), *groups_end = g + s->groups;
    const u32 *strip = (const u32 *)groups_end, *tags = strip + s->strips;
    u32 n = s->n, restored = DL_NONE;

    gfx3d_begin_prim();
    if (!ge.hidden) {
        const DlLoose *loose = (const DlLoose *)(tags + n);
        gfx3d_skin_begin(n);
        for (u32 at = 0; g < groups_end; g++, at++) {
            u32 k = g->n, i = 0;
            if (g->restore != DL_NONE) ge_restore((restored = dl[g->restore]) & 31);
            ge_load_clip();
            if (g->lit) i = ge_light_table(sArgb, tags, k);
            for (; i < k; i++) sArgb[i] = (tags[i] & DLV_LIT ? ge_light(tags[i]) : tags[i] & 0xffffff) | ge.alpha;
            for (i = 0; i < s->loose; i++)
                if (loose[i].group == at) gfx3d_loose[i] = ge_light(loose[i].tag) | ge.alpha;
            gfx3d_skin_group(v, k);
            v += k;
            tags += k;
        }
        if (s->keeps) gfx3d_skin_keep(v - n, tags - n, n);
        if (ge.special) finish_special(sSkin.out, v - n, n, tags - n, (n - 1) * 32);
        gfx3d_skin_end(strip, s->strips, n);
    }
    if (s->last_normal) ge.normal = s->last_normal;
    if (s->last_restore != DL_NONE && ((restored ^ dl[s->last_restore]) & 31 || restored == DL_NONE))
        ge_restore(dl[s->last_restore] & 31);
}

/* One by one. */
static enum { MIX_HIDDEN, MIX_IMMEDIATE, MIX_GATHER } sMix;
static u32 sMixType;
static OutVert *sMixStart;      /* the stage, or the output when nothing speaks against it yet */

void gfx3d_mixed_begin(u32 type) {
    gfx3d_begin_prim();
    sMixType = type;
    sMix = ge.hidden ? MIX_HIDDEN : ge.special ? MIX_IMMEDIATE : MIX_GATHER;
    if (sMix == MIX_HIDDEN) return;
    if (sMix == MIX_IMMEDIATE) { gfx3d_imm_begin(type); return; }
    sMixStart = (OutVert *)ge.out->p;
    if (type < 2 || (u8 *)(sMixStart + DL_GATHER_MAX) > ge.out->end) sMixStart = sStage;
    gather_begin(sMixStart);
}

void gfx3d_mixed_verts(const DlVert *v, u32 n) {
    u32 rgb = ge.color, tag = DLV_KEEP;
    if (sMix != MIX_GATHER) {
        if (sMix == MIX_IMMEDIATE) gfx3d_imm_verts(v, n);
        return;
    }
    ge_load_clip();
    u32 i = 0;
    if (n > 2 && v[0].col & DLV_LIT) {
        while (i < n && v[i].col & DLV_LIT) { sArgb[i] = v[i].col; i++; }
        i = ge_light_table(sArgb, sArgb, i);
        if (i) rgb = sArgb[i - 1] & 0xffffff;
    }
    for (; i < n; i++) {
        if (v[i].col != tag) {
            tag = v[i].col;
            if (tag & DLV_LIT) { ge.normal = tag; rgb = ge_light(tag); }
            else if (!(tag & DLV_KEEP)) rgb = tag;
        }
        sArgb[i] = rgb | ge.alpha;
    }
    ge.color = rgb;
    sGather.v = v;
    sGather.end = v + n;
    sGather.argb = sArgb;
    vtx_gather(&sGather);
}

void gfx3d_mixed_end(void) {
    if (sMix == MIX_IMMEDIATE) { gfx3d_imm_end(); return; }
    if (sMix == MIX_HIDDEN) return;
    u32 n = (u32)(sGather.d - sMixStart);
    if (n < 3) return;
    if (full_matrix()) finish_uv(sMixStart, sMixStart + n);
    if (sMixStart != sStage) {
        if (!(finish_codes(sMixStart, n) & OC_CLIP)) {      /* visible, or a bit over the edges */
            sMixStart[n - 1].flags = PVR_CMD_VERTEX_EOL;
            ge.out->p = (u8 *)(sMixStart + n);
            ge.vtx_count += n;
            ge.poly_count += n - 2;
            return;
        }
        memcpy(sStage, sMixStart, n * sizeof *sStage);
    } else {
        finish_codes(sStage, n);
    }
    if (sMixType >= 2) assemble_strip(sStage, 0, n);
    else assemble_polygons(sStage, n, sMixType == 0 ? 3 : 4);
}

/* Transforms parts of a batch that is not outside. n: at least the number of its vertices. colors: table for the
 * numbers in DlVert.col, or NULL. */
void gfx3d_run_batch(GfxPart *part, u32 n, u32 kind, const u32 *colors) {
    bool matrix = full_matrix();
    u32 drawn = 0;
    VtxRun *r = &gfx3d_vtx;

    r->part = part;
    r->us = matrix ? 1.0f : ge.uv[0];
    r->vs = matrix ? 1.0f : ge.uv[4];
    r->color = colors ? (u32)(uintptr_t)colors : ge.alpha;
    for (;;) {
        OutVert *start = r->d = (OutVert *)ge.out->p;
        if (no_room(start + n)) break;
        int stopped = 0;
        if (kind != BOX_CLIP) (colors ? vtx_run_all_tab : vtx_run_all)(r);
        else stopped = (colors ? vtx_run_test_tab : vtx_run_test)(r);
        if (matrix) finish_uv(start, r->d);
        ge.out->p = (u8 *)r->d;
        drawn += (u32)(r->d - start);
        if (!stopped) break;
        /* Codes of the sides mean nothing for vertices behind the eye. */
        if (!(r->all & OC_NEAR) && (r->any & OC_NEAR || !r->all)) strip_clip(r->v, r->next, colors);
        /* The rest of this part. */
        if (r->next != r->part[-1].end) (--r->part)->v = r->next;
        else if (!r->part->v) break;
    }
    ge.vtx_count += drawn;
    ge.poly_count += drawn / 2;
}

void gfx3d_batch(const DlBatch *b, const DlVert *v) {
    static u32 colors[DL_BATCH_COLORS] __attribute__((aligned(32)));
    const u32 *tags = b->colors ? (const u32 *)(b + 1) : NULL;
    u32 kind;

    if (ge.attr != ge.attr_next) { ge.attr = ge.attr_next; ge.hdr_dirty = true; }
    ge_load_clip();
    kind = classify(b);
    if (kind == BOX_OUTSIDE) return;
    gfx3d_begin_prim();
    if (ge.hidden) return;
    if (tags) {
        u32 n = b->colors, i = 0;
        if (b->lit) i = ge_light_table(colors, tags, b->lit);
        for (; i < n; i++) colors[i] = resolve_color(tags[i]) | ge.alpha;
    }
    if (ge.special) batch_special(v, v + b->n, tags, colors);
    else {
        GfxPart part[2] = { { v, v + b->n }, { NULL, NULL } };
        gfx3d_run_batch(part, b->n, kind, tags ? colors : NULL);
    }
}

/* --- frame ------------------------------------------------------------------------------------------------- */

void gfx3d_draw_frame_begin(void) {
    memset(sRowsOf, 0, sizeof sRowsOf);
    memset(sHdrLast, 0, sizeof sHdrLast);
    if (!(dc_frame_number & 0x7fff)) gfx3d_hdr_serial++;     /* the frame numbers of the entries start again */
}

/* Colour behind everything: the clear colour of the 3D picture, or the 2D backdrop when the 3D
 * picture is off or has a transparent background. */
void gfx3d_background(float *r, float *g, float *b) {
    u32 clear = R32(0x350), c = dc_pal_bg[0][0];
    if ((R32(0x000) & 0x108) == 0x108 && (clear & 0x1f0000)) c = clear;
    *r = (float)(c & 31) * (1.0f / 31.0f);
    *g = (float)((c >> 5) & 31) * (1.0f / 31.0f);
    *b = (float)((c >> 10) & 31) * (1.0f / 31.0f);
}

/* The DS looks fog up by depth (w here, 24 bits): 32 densities from FOG_OFFSET on, 0x400 >> shift
 * apart in units of 512. The PVR table has 128 entries over 1/w, eight powers of two: entry i holds
 * the density at density_register * z == 2^(i >> 4) * (16 + (i & 15)) / 16. */
void gfx3d_apply_fog(void) {
    static u32 seen[11];
    static float table[129];
    u32 now[11];

    now[0] = R_DISP3DCNT & 0xf80;
    now[1] = R16(0x35c) & 0x7fff;
    now[2] = R32(0x358);
    memcpy(&now[3], &dc_reg[0x360], 32);
    if (!memcmp(now, seen, sizeof now) || !(now[0] & 0x80)) return;
    memcpy(seen, now, sizeof now);

    float step = (float)((0x400u >> ((now[0] >> 8) & 15)) << 9), start = (float)(now[1] << 9);
    if (step < 512.0f) step = 512.0f;
    /* Farthest w of the table: where the last density is reached. Register: 1.7 mantissa, exponent. */
    union { float f; u32 u; } density = { .f = (start + 32.0f * step) * (1.0f / 4096.0f) / GFX_ZSCALE };
    density.u &= 0xffff0000;
    float w_far = density.f * GFX_ZSCALE * 4096.0f;
    const u8 *tab = &dc_reg[0x360];
    for (int i = 0; i <= 128; i++) {
        float scaled = (float)(1 << (i >> 4)) * (float)(16 + (i & 15)) * (1.0f / 16.0f);
        float pos = (w_far / scaled - start) / step, k = tab[0] & 127;
        if (pos >= 32.0f) {
            k = tab[31] & 127;
        } else if (pos > 1.0f) {
            int j = (int)pos;           /* tab[j - 1] at j, tab[j] at j + 1 */
            float a = tab[j - 1] & 127, b = tab[j] & 127;
            k = a + (b - a) * (pos - (float)j);
        }
        table[i] = k * (1.0f / 127.0f);
    }
    u32 c = now[2];
    pvr_fog_table_color(1.0f, (c & 31) * (1.0f / 31.0f), ((c >> 5) & 31) * (1.0f / 31.0f),
                        ((c >> 10) & 31) * (1.0f / 31.0f));
    pvr_fog_table_custom(table);
    pvr_fog_far_depth(density.f);
}
