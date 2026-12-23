/* Drawing: polygon headers, vertex output, clipping, fog and background colour. */
#include "gfx3d.h"
#include <string.h>

static u32 sLastHdr[GL_COUNT][4];   /* last header written to each list */
static u32 sHdr[4];                 /* header for the current state */

/* --- polygon state ----------------------------------------------------------------------------------- */

static void update_header(void) {
    u32 attr = ge.attr, mode = (attr >> 4) & 3, alpha = (attr >> 16) & 31, cull = (attr >> 6) & 3;
    u32 fmt = (ge.teximage >> 26) & 7, gen = ge.teximage >> 30;
    const GfxTex *tex = NULL;
    pvr_poly_hdr_t h;

    ge.hdr_dirty = false;
    /* Shadow volumes have no user in the game; alpha 0 (wire frame) neither. */
    ge.hidden = mode == 3 || alpha == 0 || cull == 0;
    if (ge.hidden) return;
    if (fmt) tex = gfx3d_tex_get(ge.teximage, ge.pltt << (fmt == 2 ? 3 : 4));

    bool decal = mode == 1;
    u32 kind = tex && !decal ? tex->kind : TK_OPAQUE;
    u32 list = alpha < 31 || kind == TK_ALPHA ? GL_TR : kind == TK_CUTOUT ? GL_PT : GL_OP;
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
    }
    sHdr[0] = h.cmd; sHdr[1] = h.mode1; sHdr[2] = h.mode2; sHdr[3] = h.mode3;
}

/* Texture coordinates come in 1/16 texel. */
static void update_uv(void) {
    float iw = 1.0f / (float)(128u << ((ge.teximage >> 20) & 7));
    float ih = 1.0f / (float)(128u << ((ge.teximage >> 23) & 7));
    ge.uv_dirty = false;
    if ((ge.teximage >> 30) == 1) {
        ge.uv[0] = ge.tex[0][0] * iw; ge.uv[1] = ge.tex[1][0] * iw;
        ge.uv[2] = (ge.tex[2][0] + ge.tex[3][0]) * iw;
        ge.uv[3] = ge.tex[0][1] * ih; ge.uv[4] = ge.tex[1][1] * ih;
        ge.uv[5] = (ge.tex[2][1] + ge.tex[3][1]) * ih;
    } else {
        ge.uv[0] = iw; ge.uv[4] = ih;
        ge.uv[1] = ge.uv[2] = ge.uv[3] = ge.uv[5] = 0.0f;
    }
}

static void put_header(void) {
    if (ge.uv_dirty) update_uv();
    if (ge.hdr_dirty) update_header();
    if (ge.hidden) return;
    u32 *last = sLastHdr[ge.out - gfx_out];
    if (last[0] == sHdr[0] && last[1] == sHdr[1] && last[2] == sHdr[2] && last[3] == sHdr[3]) return;
    if (ge.out->p + 32 > ge.out->end) { ge.hidden = true; ge.hdr_dirty = true; return; }
    memcpy(last, sHdr, 16);
    u32 *d = (u32 *)ge.out->p;
    arch_dcache_alloc_line_with_value(d, sHdr[0]);
    d[1] = sHdr[1]; d[2] = sHdr[2]; d[3] = sHdr[3];
    d[4] = d[5] = d[6] = d[7] = 0;
    ge.out->p += 32;
}

void gfx3d_begin_prim(void) {
    if (!dc_frame_open) dc_frame_begin();
    if (ge.attr != ge.attr_next) { ge.attr = ge.attr_next; ge.hdr_dirty = true; }
    put_header();
}

/* --- vertex output ----------------------------------------------------------------------------------- */

typedef struct { u32 flags; float x, y, z, u, v; u32 argb, oargb; } OutVert;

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
    OC_NEAR = 1, OC_FAR = 2, OC_L = 4, OC_R = 8, OC_T = 16, OC_B = 32,
    CC_L = 0x100, CC_R = 0x200, CC_T = 0x400, CC_B = 0x800,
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
    GVert buf[2][12];
    GVert *in = buf[0], *out = buf[1];
    u32 n = 3;

    in[0] = *a; in[1] = *b; in[2] = *c;
    /* A vertex behind the eye makes the codes of the side planes meaningless: test them all. */
    if (codes & OC_NEAR) codes |= OC_CLIP;
    for (u32 i = 0; i < 7; i++) {
        if (!(codes & plane_code[i])) continue;
        u32 m = 0;
        const GVert *p = &in[n - 1];
        float dp = plane_distance(p, i);
        for (u32 k = 0; k < n; k++) {
            const GVert *q = &in[k];
            float dq = plane_distance(q, i);
            if ((dp >= 0.0f) != (dq >= 0.0f)) {
                float t = dp / (dp - dq);
                GVert *o = &out[m++];
                o->x = p->x + (q->x - p->x) * t; o->y = p->y + (q->y - p->y) * t;
                o->w = p->w + (q->w - p->w) * t; o->z = p->z + (q->z - p->z) * t;
                o->u = p->u + (q->u - p->u) * t; o->v = p->v + (q->v - p->v) * t;
                o->argb = mix_color(p->argb, q->argb, t);
                o->oargb = mix_color(p->oargb, q->oargb, t);
            }
            if (dq >= 0.0f) out[m++] = *q;
            p = q; dp = dq;
        }
        GVert *t = in; in = out; out = t;
        n = m;
        if (n < 3) return;
    }

    OutVert *d = (OutVert *)ge.out->p;
    if ((u8 *)(d + n) > ge.out->end) return;
    /* A convex polygon as a strip: 0, 1, n-1, 2, n-2, ... */
    u32 lo = 1, hi = n - 1;
    project(d++, PVR_CMD_VERTEX, &in[0]);
    for (u32 k = 1; k < n; k++) {
        const GVert *g = k & 1 ? &in[lo++] : &in[hi--];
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
    if ((u8 *)(d + 4) > ge.out->end) { close_run(); return; }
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

static void push(float x, float y, float z, s16 s, s16 t, u32 rgb) {
    u32 i = ge.prim >= 2 ? im.n & 3 : im.n;
    GVert *g = &im.v[i];
    float fs = s, ft = t, fx = x, fy = y, fz = z, fw = 1.0f;

    ge_ftrv(&fx, &fy, &fz, &fw);
    g->x = fx; g->y = fy; g->w = fz; g->z = fw;
    g->argb = rgb | ge.alpha;
    g->oargb = 0;
    if (ge.special) {
        u32 gen = ge.teximage >> 30;
        if (gen >= 2) {     /* environment mapping: the coordinates come from the normal or the position */
            float a = x * (1.0f / 4096.0f), b = y * (1.0f / 4096.0f), c = z * (1.0f / 4096.0f);
            if (gen == 2) {
                a = (float)((s32)(ge.normal << 22) >> 22) * (1.0f / 512.0f);
                b = (float)((s32)(ge.normal << 12) >> 22) * (1.0f / 512.0f);
                c = (float)((s32)(ge.normal << 2) >> 22) * (1.0f / 512.0f);
            }
            fs += a * ge.tex[0][0] + b * ge.tex[1][0] + c * ge.tex[2][0];
            ft += a * ge.tex[0][1] + b * ge.tex[1][1] + c * ge.tex[2][1];
        }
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

/* The usual case: transform straight into the output buffer. The buffer pointer only moves when the
 * whole strip is in front of the near plane and needs no clipping. */
void gfx3d_strip(const DlVert *v, u32 n) {
    if (ge.hidden) return;
    OutVert *d = (OutVert *)ge.out->p;
    if (ge.special) goto slow;
    if ((u8 *)(d + n) > ge.out->end) return;

    float min_x = 1e9f, max_x = -1e9f, min_y = 1e9f, max_y = -1e9f;
    const float u0 = ge.uv[0], u1 = ge.uv[1], u2 = ge.uv[2], v0 = ge.uv[3], v1 = ge.uv[4], v2 = ge.uv[5];
    const u32 alpha = ge.alpha;
    u32 argb = ge.color | alpha, tag = DLV_KEEP;

    for (u32 i = n; i; i--, v++) {
        float x = v->x, y = v->y, w = v->z, z = 1.0f;
        __asm__("pref @%0" : : "r"(v + 2));
        ge_ftrv(&x, &y, &w, &z);
        if (z <= 0.0f || w < MIN_W || z > 2.0f * w) { v -= n - i; goto slow; }
        float iw = ge_recip(w);
        float s = v->s, t = v->t;
        x *= iw; y *= iw;
        if (v->col != tag) {
            tag = v->col;
            argb = (tag & DLV_LIT ? ge_light(tag) : tag & DLV_KEEP ? ge.color : tag) | alpha;
        }
        put_vertex(d++, i == 1 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX, x, y, iw * GFX_ZSCALE,
                   s * u0 + t * u1 + u2, s * v0 + t * v1 + v2, argb, 0);
        if (x < min_x) min_x = x;
        if (x > max_x) max_x = x;
        if (y < min_y) min_y = y;
        if (y > max_y) max_y = y;
    }
    if (max_x < ge.lim[0] || min_x > ge.lim[1] || max_y < ge.lim[2] || min_y > ge.lim[3]) return;
    if (min_x < ge.cut[0] || max_x > ge.cut[1] || min_y < ge.cut[2] || max_y > ge.cut[3]) { v -= n; goto slow; }
    ge.out->p = (u8 *)d;
    ge.poly_count += n - 2;
    ge.vtx_count += n;
    return;

slow: {
        u32 keep = ge.color;
        s32 prim = ge.prim;
        ge.prim = 2;
        im.n = 0;
        im.last = NULL;
        gfx3d_imm_verts(v, n);
        close_run();
        ge.prim = prim;
        ge.color = keep;
    }
}

/* --- frame ------------------------------------------------------------------------------------------------- */

void gfx3d_draw_frame_begin(void) {
    memset(sLastHdr, 0, sizeof sLastHdr);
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
