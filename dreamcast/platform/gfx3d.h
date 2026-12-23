/* Internal interface of the 3D renderer: gfx3d.c, gfx3d_draw.c, gfx3d_dl.c, gfx3d_tex.c,
 * gfx3d_api.c, video.c. */
#ifndef GFX3D_H
#define GFX3D_H

#include "dc_platform.h"

/* --- primitive buffers (video.c) -------------------------------------------------------------
 * All polygon lists are collected in main memory and sent by DMA at the end of the frame, so
 * opaque, punch-through and translucent polygons can be mixed freely. */
enum { GL_OP, GL_PT, GL_TR, GL_COUNT };

typedef struct {
    u8 *p;      /* next free byte, 32-byte aligned */
    u8 *end;    /* nothing may be written past this */
} GfxOut;

extern GfxOut gfx_out[GL_COUNT];
extern bool dc_frame_open;
extern u32 dc_frame_number;
void dc_wait_render(void);              /* until textures unused for two frames are free */

/* --- registers -------------------------------------------------------------------------------- */
#define R16(a) (*(vu16 *)&dc_reg[(a) & 0x1fff])
#define R32(a) (*(vu32 *)&dc_reg[(a) & 0x1fff])
#define R_DISP3DCNT R16(0x060)

/* PVR depth is GFX_ZSCALE / w. w is 1/80..4096, so depth is 1e-6..0.5. */
#define GFX_ZSCALE (1.0f / 256.0f)

/* --- geometry engine state (gfx3d.c) ----------------------------------------------------------- */
typedef float Mat4[4][4] __attribute__((aligned(32))); /* rows; vectors are rows: v' = v * M */

typedef struct {
    float x, y, w, z;   /* x, y: screen position * w; z: distance from the near plane (clip z + w) */
    float u, v;
    u32 argb;           /* alpha is already the polygon alpha */
    u32 oargb;
} GVert;

typedef struct {
    Mat4 pos, vec;      /* while level is negative */
    Mat4 proj, tex;
    Mat4 view;          /* proj * viewport */
    float (*clip)[4];   /* pos * view for vertices in 1/4096 units */
    s32 level;          /* the position and direction matrix are those of this level of the stack */
    u8 mode;
    u8 pos_sp, proj_sp;
    bool view_dirty, clip_dirty, light_dirty, uv_dirty;
    bool planes_dirty;  /* ge.clip or ge.lim changed since the planes of gfx3d_draw.c were made */
    u8 vp[4];           /* VIEWPORT command: x1, y1, x2, y2 */
    float out_x, out_y, out_w, out_h;   /* output rectangle of the full DS screen */
    float lim[4];       /* left, right, top, bottom edge of the viewport, output pixels */
    float cut[4];       /* the same, but far outside where the edge is the edge of the picture */
    float guard;

    u32 color;          /* current vertex colour, 0x00rrggbb */
    u32 normal;         /* last NORMAL parameter */
    s16 s, t;           /* last TEXCOORD */
    s16 vx, vy, vz;     /* last vertex */

    u32 attr_next, attr;    /* POLYGON_ATTR: written, and latched by BEGIN_VTXS */
    u32 teximage, pltt;
    bool hdr_dirty;
    u32 alpha;          /* polygon alpha << 24 */
    bool special;       /* toon/highlight or texture coordinates from normal/vertex */
    bool hidden;        /* polygons with this state are not drawn */
    GfxOut *out;        /* list for the current state */
    float uv[6];        /* u = s*uv0 + t*uv1 + uv2, v = s*uv3 + t*uv4 + uv5 */

    s32 prim;           /* BEGIN_VTXS type, -1 outside */
    u32 poly_count, vtx_count;
} GeState;

extern GeState ge;
extern const u8 ge_param_count[256];

void ge_exec(u32 op, const u32 *p);             /* one command */
void ge_run(u32 first, const u32 *p, const u32 *end);   /* packed command words */
void ge_update_clip(void);
void ge_restore(u32 level);                     /* MTX_RESTORE */
u32 ge_light(u32 normal);                       /* NORMAL parameter -> 0x00rrggbb */
/* Colours with alpha for DLV_LIT words. Returns n, or 0 when ge_light has to do them one by one. out may
 * be the same as normals. */
u32 ge_light_table(u32 *out, const u32 *normals, u32 n);
void ge_update_counters(void);

/* Brings ge.clip up to date. While clip_dirty is not set XMTRX holds ge.clip: everything else that
 * uses XMTRX sets clip_dirty. */
static inline void ge_load_clip(void) {
    if (ge.clip_dirty) ge_update_clip();
}

/* Transforms (x, y, z, w) by XMTRX. */
static inline void ge_ftrv(float *x, float *y, float *z, float *w) {
    register float a __asm__("fr0") = *x;
    register float b __asm__("fr1") = *y;
    register float c __asm__("fr2") = *z;
    register float d __asm__("fr3") = *w;
    __asm__("ftrv xmtrx,fv0" : "+f"(a), "+f"(b), "+f"(c), "+f"(d));
    *x = a; *y = b; *z = c; *w = d;
}

static inline float ge_recip(float w) { return frsqrt(w * w); }  /* w > 0 */

/* --- drawing (gfx3d_draw.c) ---------------------------------------------------------------------- */
typedef struct {
    float x, y, z;
    s16 s, t;
    u32 col;            /* DLV_*, or 0x00rrggbb */
} DlVert;               /* 20 bytes */
#define DLV_LIT  0x80000000u    /* low 30 bits: NORMAL parameter */
#define DLV_KEEP 0x40000000u    /* use the current vertex colour */

void gfx3d_begin_prim(void);                    /* latch polygon attributes, write the header */
/* Strips without state changes between them. DLV_END marks the last vertex of a strip. Below it is
 * 0x00rrggbb, or with colors != 0 an index into the DlVert.col words that follow the DlBatch. */
typedef struct {
    u32 n, colors, lit;             /* lit: colour words at the beginning that are DLV_LIT */
    float center[3], extent[3];     /* box around all vertices */
    float radius;                   /* sphere around the box */
} DlBatch;
#define DLV_END  0x10000000u
#define DL_BATCH_COLORS 256         /* most colour words of a batch */
void gfx3d_batch(const DlBatch *b, const DlVert *v);
/* Primitives with matrix changes between their vertices, the skins of the characters. The vertices are
 * in the order of their matrices. Behind the DlSkin: its groups, the lengths of its strips, and one
 * DlVert.col word per vertex. DlVert.col is the place in the strips * 32 there. */
typedef struct { u32 restore, n, lit; } DlGroup;    /* word offset of the level or DL_NONE; lit: only DLV_LIT */
typedef struct {
    u32 n, groups, strips;
    u32 last_restore;               /* what the last MTX_RESTORE was, or DL_NONE */
    u32 last_normal;                /* DlVert.col word of the last vertex with a normal, or 0 */
} DlSkin;
#define DL_NONE 0xffffffffu
#define DL_GATHER_MAX 192           /* vertices */
void gfx3d_skin(const DlSkin *s, const DlVert *v, const u32 *dl);
/* The same one by one, for primitives with other commands between their vertices. */
void gfx3d_mixed_begin(u32 type);
void gfx3d_mixed_verts(const DlVert *v, u32 n);
void gfx3d_mixed_end(void);
void gfx3d_imm_begin(u32 type);
void gfx3d_imm_vertex(void);                    /* ge.vx.. ; ge.clip must be in XMTRX */
void gfx3d_imm_verts(const DlVert *v, u32 n);   /* part of a primitive with matrix changes */
void gfx3d_imm_end(void);
extern u32 gfx3d_list_full;                     /* bit for each list that had no room for a polygon */
extern u32 gfx3d_hdr_serial;                    /* changes when finished headers become invalid */
void gfx3d_draw_frame_begin(void);
void gfx3d_apply_fog(void);
void gfx3d_background(float *r, float *g, float *b);

/* --- display lists (gfx3d_dl.c) -------------------------------------------------------------------- */
void gfx3d_dl_call(const u32 *dl, u32 size);    /* bytes; may keep a compiled copy */

/* --- textures (gfx3d_tex.c) -------------------------------------------------------------------------- */
enum { TK_OPAQUE, TK_CUTOUT, TK_ALPHA };
typedef struct GfxTex {
    u32 key, pltt;      /* TEXIMAGE_PARAM without coordinate modes; palette byte address */
    struct GfxTex *next;
    pvr_ptr_t vram;
    u32 mode3;          /* PVR header word */
    u8 kind;            /* TK_* */
    u32 last_used;      /* frame number */
    u32 lo[3], hi[3];   /* source ranges: texels, 4x4 index data, palette */
} GfxTex;

GfxTex *gfx3d_tex_get(u32 teximage, u32 pltt);    /* NULL: no texture memory left */
void gfx3d_tex_init(void);
void gfx3d_tex_frame_begin(void);
void gfx3d_tex_keep(void);              /* the last picture is shown again: keep its textures */

#endif /* GFX3D_H */
