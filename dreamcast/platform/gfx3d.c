/* Geometry engine: command decoding, matrices, lighting. Commands arrive from three sources and
 * all end in ge_exec(): single port writes (dc_ge_write), packed command words (ge_run), and the
 * compiled display lists of gfx3d_dl.c.
 *
 * Matrices are kept as floats in the layout of the DS (row vectors), which is also the layout the
 * SH-4 matrix unit expects. */
#include "gfx3d.h"
#include <string.h>

GeState ge __attribute__((aligned(32)));

/* Each stack level holds a position and a direction matrix, and what was last computed from them:
 * models store the matrices of their joints and restore each of them several times. */
typedef struct {
    Mat4 clip;
    float light[2][4];              /* the vectors of the only light */
    u32 clip_serial, light_serial;  /* sViewSerial, sLight.serial of then; 0: out of date */
    u32 fill[6];
    Mat4 pos, vec;
} Level;
static Level sStack[32] __attribute__((aligned(32)));
static u32 sViewSerial;
static Mat4 sProjStack, sTexStack;

/* What light_run (gfx3d_vtx.s) needs to know about one light. The vectors are in the space of the
 * normals; the colours are material times light, 0..255. */
typedef struct {
    float obj[4], half[4];
    float base[3], dif[3], spe[3];  /* base: emission and the ambient part of all lights, less 0.5,
                                     * only in the first; dif: half of it */
    u32 alpha;
    const u8 *table;
} LightRun;
void light_run(u32 *out, const u32 *normals, u32 n, const LightRun *l);
void light_table(u32 *out, const u32 *normals, u32 n, const LightRun *l);
/* Rows of m times the vectors v and v + 4, to out and out + 4. */
void light_vectors(float *out, const float *m, const float *v);

static struct {
    LightRun run[4];        /* the enabled lights in their order */
    u32 count, enabled;
    u32 serial;             /* changes with dir and enabled */
    bool colors_dirty;
    bool use_table, has_specular;
    float dir[4][2][4];     /* view space: light vectors and half vectors for the highlight, scaled */
    float color[4][3];      /* 0..1 */
    u32 color_word[4];      /* the last parameters */
    float amb[4], dif[4], spe[4], emi[4];   /* 0..255 */
    u32 dif_amb, spe_emi;   /* the last parameters */
    u8 shininess[128];
} sLight __attribute__((aligned(32)));

#define FX (1.0f / 4096.0f)

const u8 ge_param_count[256] = {
    [0x10] = 1, [0x12] = 1, [0x13] = 1, [0x14] = 1, [0x16] = 16, [0x17] = 12, [0x18] = 16,
    [0x19] = 12, [0x1a] = 9, [0x1b] = 3, [0x1c] = 3,
    [0x20] = 1, [0x21] = 1, [0x22] = 1, [0x23] = 2, [0x24] = 1, [0x25] = 1, [0x26] = 1, [0x27] = 1,
    [0x28] = 1, [0x29] = 1, [0x2a] = 1, [0x2b] = 1,
    [0x30] = 1, [0x31] = 1, [0x32] = 1, [0x33] = 1, [0x34] = 32,
    [0x40] = 1, [0x50] = 1, [0x60] = 1, [0x70] = 3, [0x71] = 2, [0x72] = 1,
};

/* --- matrices ------------------------------------------------------------------------------------ */

static inline void mtx_copy(Mat4 d, Mat4 s) {
    float *to = d[0];
    const float *from = s[0];
    u32 n = 2;
    __asm__ __volatile__("fschg\n"
                         "1:\tfmov\t@%1+, dr0\n\tdt\t%2\n\tfmov\t@%1+, dr2\n\tadd\t#32, %0\n"
                         "\tfmov\t@%1+, dr4\n\tfmov\t@%1+, dr6\n"
                         "\tfmov\tdr6, @-%0\n\tfmov\tdr4, @-%0\n\tfmov\tdr2, @-%0\n\tfmov\tdr0, @-%0\n"
                         "\tbf/s\t1b\n\tadd\t#32, %0\n\tfschg"
                         : "+r"(to), "+r"(from), "+r"(n)
                         : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
}

static void mtx_identity(Mat4 d) {
    memset(d, 0, sizeof(Mat4));
    d[0][0] = d[1][1] = d[2][2] = d[3][3] = 1.0f;
}

/* Reads a matrix parameter block with 4x4, 4x3 or 3x3 values. */
static void mtx_read(Mat4 d, const u32 *p, u32 rows, u32 cols) {
    const s32 *s = (const s32 *)p;
    float *o = d[0], *end = d[rows];
    for (; o < end; o += 4) {
        float a = (float)s[0], b = (float)s[1], c = (float)s[2];
        o[0] = a * FX; o[1] = b * FX; o[2] = c * FX;
        o[3] = cols == 4 ? (float)s[3] * FX : 0.0f;
        s += cols;
    }
    if (rows == 3) o[0] = o[1] = o[2] = 0.0f;
    if (rows == 3 || cols == 3) d[3][3] = 1.0f;
}

static void touch_pos(void) { ge.clip_dirty = true; }
static void touch_vec(void) { ge.light_dirty = true; }

static bool sTexIdentity;       /* known to be so */

static void mtx_changed(void) {
    switch (ge.mode) {
    case 0: ge.view_dirty = ge.clip_dirty = true; break;
    case 1: touch_pos(); break;
    case 2: touch_pos(); touch_vec(); break;
    case 3: ge.uv_dirty = true; sTexIdentity = false; break;
    }
}

/* RESTORE only notes the level (ge.level); this copies its matrices before something changes them. */
static void own_matrices(void) {
    if (ge.level < 0) return;
    mtx_copy(ge.pos, sStack[ge.level].pos);
    mtx_copy(ge.vec, sStack[ge.level].vec);
    ge.level = -1;
}

static void mtx_load(Mat4 m) {
    switch (ge.mode) {
    case 0: mtx_copy(ge.proj, m); break;
    case 1: own_matrices(); mtx_copy(ge.pos, m); break;
    case 2: ge.level = -1; mtx_copy(ge.pos, m); mtx_copy(ge.vec, m); break;
    case 3: mtx_copy(ge.tex, m); break;
    }
    mtx_changed();
}

static void mtx_mult(Mat4 m) {
    switch (ge.mode) {
    case 0: mtx_mul(ge.proj, m, ge.proj); break;
    case 1: own_matrices(); mtx_mul(ge.pos, m, ge.pos); break;
    case 2: own_matrices(); mtx_mul(ge.pos, m, ge.pos); mtx_mul(ge.vec, m, ge.vec); break;
    case 3: mtx_mul(ge.tex, m, ge.tex); break;
    }
    mtx_changed();
    ge.clip_dirty = true;       /* XMTRX was used */
}

static void row_scale(Mat4 m, const float s[3]) {
    float *p = m[0];
    for (int r = 0; r < 3; r++, p += 4) {
        float k = s[r], a = p[0] * k, b = p[1] * k, c = p[2] * k, d = p[3] * k;
        p[0] = a; p[1] = b; p[2] = c; p[3] = d;
    }
}

static void row_translate(Mat4 m, const float t[3]) {
    for (int c = 0; c < 4; c++) m[3][c] += t[0] * m[0][c] + t[1] * m[1][c] + t[2] * m[2][c];
}

static Mat4 *current_matrix(void) {
    if (ge.mode == 1 || ge.mode == 2) own_matrices();
    return ge.mode == 0 ? &ge.proj : ge.mode == 3 ? &ge.tex : &ge.pos;
}

static void mtx_store(u32 i) {
    if (ge.mode == 0) mtx_copy(sProjStack, ge.proj);
    else if (ge.mode == 3) mtx_copy(sTexStack, ge.tex);
    else if (ge.level != (s32)i) {
        Level *l = &sStack[i];
        mtx_copy(l->pos, ge.level < 0 ? ge.pos : sStack[ge.level].pos);
        mtx_copy(l->vec, ge.level < 0 ? ge.vec : sStack[ge.level].vec);
        l->clip_serial = l->light_serial = 0;
    }
}

void ge_restore(u32 i) {
    if (ge.mode == 0) mtx_copy(ge.proj, sProjStack);
    else if (ge.mode == 3) mtx_copy(ge.tex, sTexStack);
    else {
        ge.level = (s32)i;
        ge.light_dirty = true;
    }
    mtx_changed();
}

static void mtx_push(void) {
    mtx_store(ge.pos_sp & 31);
    if (ge.mode == 1 || ge.mode == 2) ge.pos_sp = (ge.pos_sp + 1) & 31;
    else if (ge.mode == 0) ge.proj_sp = 1;
}

static void mtx_pop(s32 n) {
    if (ge.mode == 1 || ge.mode == 2) ge.pos_sp = (ge.pos_sp - n) & 31;
    else if (ge.mode == 0) ge.proj_sp = 0;
    ge_restore(ge.pos_sp);
}

/* --- viewport ------------------------------------------------------------------------------------- */

/* The 2D objects of the menus are being drawn: see update_view and new_texture. */
bool gfx3d_menu;
static float sMenuEnd = 480.0f;

/* A page is put together from two screens: their old edges cut nothing. */
static void __attribute__((noinline, cold)) menu_limits(void) {
    const float far = 2048.0f, end = GFX_TOP + sMenuEnd;
    ge.lim[0] = 0.0f; ge.lim[1] = 640.0f; ge.lim[2] = GFX_TOP; ge.lim[3] = end;
    ge.cut[0] = -far; ge.cut[1] = 640.0f + far;
    ge.cut[2] = GFX_TOP - far;
    ge.cut[3] = sMenuEnd < 480.0f ? end : end + far;
}

static void update_view(void) {
    static Mat4 port;
    float sx = ge.out_w * (1.0f / 256.0f), sy = ge.out_h * (1.0f / 192.0f);
    float l = ge.out_x + ge.vp[0] * sx, r = ge.out_x + (ge.vp[2] + 1) * sx;
    float t = ge.out_y + (191 - ge.vp[3]) * sy, b = ge.out_y + (192 - ge.vp[1]) * sy;
    const float far = 2048.0f;

    /* Columns are the outputs of ge_ftrv: x, y, w, z + w. */
    memset(port, 0, sizeof port);
    port[0][0] = (r - l) * 0.5f;
    port[1][1] = (t - b) * 0.5f;
    port[2][3] = 1.0f;
    port[3][0] = (l + r) * 0.5f;
    port[3][1] = (t + b) * 0.5f + GFX_TOP;
    port[3][2] = 1.0f;
    port[3][3] = 1.0f;
    mtx_mul(ge.view, ge.proj, port);

    t += GFX_TOP; b += GFX_TOP;
    ge.lim[0] = l; ge.lim[1] = r; ge.lim[2] = t; ge.lim[3] = b;
    /* The hardware clips at the edge of the picture; only inner edges need geometric clipping. */
    ge.cut[0] = l > 0.5f ? l : l - far;
    ge.cut[1] = r < 639.5f ? r : r + far;
    ge.cut[2] = t > ge.row[0] + 0.5f ? t : t - far;
    ge.cut[3] = b < ge.row[1] - 0.5f ? b : b + far;
    if (gfx3d_menu) menu_limits();
    memcpy(gfx3d_vtx.lim, ge.lim, sizeof ge.lim);
    /* Lengths of the normals of the six planes for vertices in 1/4096 units, as in gfx3d_draw.c. */
    for (int i = 0; i < 6; i++) {
        float n[3];
        for (int r = 0; r < 3; r++) {
            const float *m = ge.view[r];
            n[r] = i < 4 ? m[i >> 1] - ge.lim[i] * m[2] : i == 4 ? m[3] : m[2] + m[2] - m[3];
        }
        ge.size[i] = __builtin_sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]) * (FX * 1.0001f);
    }
    ge.view_dirty = false;
    if (!++sViewSerial) sViewSerial = 1;
}

void ge_update_clip(void) {
    static Mat4 own;
    Level *l = ge.level < 0 ? NULL : &sStack[ge.level];
    if (ge.view_dirty) update_view();
    if (l && l->clip_serial == sViewSerial) {
        ge.clip = l->clip;
        mtx_use(l->clip);
    } else {
        ge.clip = l ? l->clip : own;
        clip_matrix(ge.clip, l ? l->pos : ge.pos, ge.view);
        if (l) l->clip_serial = sViewSerial;
    }
    ge.clip_dirty = false;
    ge.planes_dirty = true;
}

void gfx3d_set_menu(bool on) {
    if (gfx3d_menu == on) return;
    gfx3d_menu = on;
    ge.view_dirty = ge.clip_dirty = true;
}

/* Objects of the menus are seen down to this line of the picture. */
void gfx3d_set_menu_end(float y) {
    if (sMenuEnd == y) return;
    sMenuEnd = y;
    ge.view_dirty = ge.clip_dirty = true;
}

void gfx3d_set_viewport(float x, float y, float w, float h) {
    /* The PVR can leave out whole tiles: it does so at an edge between two tiles. */
    int first = (int)y + GFX_TOP, end = (int)(y + h) + GFX_TOP;
    first = first % 32 ? 0 : first / 32;
    end = end % 32 ? GFX_ROWS : end / 32;
    gfx3d_clip_rows(first, end);
    ge.row[0] = first ? first * 32.0f : GFX_TOP;
    ge.row[1] = end < GFX_ROWS ? end * 32.0f : GFX_TOP + 480;
    ge.out_x = x; ge.out_y = y; ge.out_w = w; ge.out_h = h;
    ge.view_dirty = ge.clip_dirty = true;
}

/* --- lighting ------------------------------------------------------------------------------------- */

static inline float sext10(u32 v) { return (float)((s32)(v << 22) >> 22) * (1.0f / 512.0f); }

static inline u32 rgb15(u32 c) {
    u32 r = c & 31, g = (c >> 5) & 31, b = (c >> 10) & 31;
    r = r << 3 | r >> 2; g = g << 3 | g >> 2; b = b << 3 | b >> 2;
    return r << 16 | g << 8 | b;
}

static void split15(float *d, u32 c, float scale) {
    d[0] = (float)(c & 31) * scale;
    d[1] = (float)((c >> 5) & 31) * scale;
    d[2] = (float)((c >> 10) & 31) * scale;
}

/* The sign and the scale let the functions below use the ten bits of each component of a NORMAL
 * parameter at the top of a word, without shifting them down. */
#define NORMAL_SCALE (-1.0f / 2147483648.0f)

static void light_changed(void) {
    ge.light_dirty = true;
    if (!++sLight.serial) sLight.serial = 1;
}

static void __attribute__((noinline)) update_light_colors(void) {
    u32 on = ge.attr & 15, n = 0;
    split15(sLight.dif, sLight.dif_amb, 255.0f / 31.0f);
    split15(sLight.amb, sLight.dif_amb >> 16, 255.0f / 31.0f);
    split15(sLight.spe, sLight.spe_emi, 255.0f / 31.0f);
    split15(sLight.emi, sLight.spe_emi >> 16, 255.0f / 31.0f);
    sLight.use_table = (sLight.spe_emi & 0x8000) != 0;
    sLight.has_specular = (sLight.spe_emi & 0x7fff) != 0;
    float r = sLight.emi[0], g = sLight.emi[1], b = sLight.emi[2];
    for (int i = 0; on; i++, on >>= 1) {
        if (!(on & 1)) continue;
        const float *c = sLight.color[i];
        LightRun *l = &sLight.run[n++];
        l->dif[0] = sLight.dif[0] * 0.5f * c[0]; l->dif[1] = sLight.dif[1] * 0.5f * c[1];
        l->dif[2] = sLight.dif[2] * 0.5f * c[2];
        l->spe[0] = sLight.spe[0] * c[0]; l->spe[1] = sLight.spe[1] * c[1]; l->spe[2] = sLight.spe[2] * c[2];
        r += sLight.amb[0] * c[0]; g += sLight.amb[1] * c[1]; b += sLight.amb[2] * c[2];
    }
    sLight.run[0].base[0] = r - 0.5f; sLight.run[0].base[1] = g - 0.5f; sLight.run[0].base[2] = b - 0.5f;
    sLight.run[0].table = sLight.use_table ? sLight.shininess : NULL;
    sLight.count = n;
    if (sLight.enabled != (ge.attr & 15)) light_changed();
    sLight.enabled = ge.attr & 15;
    sLight.colors_dirty = false;
}

/* dot(n * V, l) == dot(n, l * Vt) */
static void __attribute__((noinline)) update_light_vectors(void) {
    u32 on = sLight.enabled, n = 0;
    Level *l = ge.level < 0 ? NULL : &sStack[ge.level];
    ge.light_dirty = false;
    if (l && sLight.count == 1) {
        if (l->light_serial != sLight.serial) {
            light_vectors(l->light[0], l->vec[0], sLight.dir[__builtin_ctz(on)][0]);
            l->light_serial = sLight.serial;
        }
        memcpy(sLight.run[0].obj, l->light, sizeof l->light);
        return;
    }
    for (int i = 0; on; i++, on >>= 1)
        if (on & 1) light_vectors(sLight.run[n++].obj, l ? l->vec[0] : ge.vec[0], sLight.dir[i][0]);
}

static inline void update_lights(void) {
    if (sLight.colors_dirty || sLight.enabled != (ge.attr & 15)) update_light_colors();
    if (ge.light_dirty) update_light_vectors();
}

/* The usual case: light_run does it. */
static inline bool single_light(void) { return sLight.count == 1 && !(sLight.use_table && sLight.shininess[0]); }

u32 ge_light(u32 normal) {
    update_lights();
    if (single_light()) {
        u32 color;
        sLight.run[0].alpha = 0;
        light_run(&color, &normal, 1, &sLight.run[0]);
        return color;
    }
    float x = (float)(s32)(normal << 22), y = (float)(s32)(normal << 12 & 0xffc00000);
    float z = (float)(s32)(normal << 2 & 0xffc00000);
    const LightRun *l = sLight.run;
    float r = l->base[0] + 0.5f, g = l->base[1] + 0.5f, b = l->base[2] + 0.5f;
    for (u32 n = sLight.count; n; n--, l++) {
        float d = fipr(x, y, z, 0.0f, l->obj[0], l->obj[1], l->obj[2], 0.0f);
        if (d > 0.0f) {
            if (d > 1.0f) d = 1.0f;
            d += d;
            r += l->dif[0] * d; g += l->dif[1] * d; b += l->dif[2] * d;
        }
        if (sLight.has_specular) {
            float s = fipr(x, y, z, 0.0f, l->half[0], l->half[1], l->half[2], 0.0f);
            s = s > 0.0f ? 2.0f * s * s - 1.0f : 0.0f;
            if (s <= 0.0f) { if (!sLight.use_table) continue; s = 0.0f; }
            if (s > 1.0f) s = 1.0f;
            if (sLight.use_table) s = sLight.shininess[(int)(s * 127.0f)] * (1.0f / 255.0f);
            r += l->spe[0] * s; g += l->spe[1] * s; b += l->spe[2] * s;
        }
    }
    if (r > 255.0f) r = 255.0f;
    if (g > 255.0f) g = 255.0f;
    if (b > 255.0f) b = 255.0f;
    return (u32)(int)r << 16 | (u32)(int)g << 8 | (u32)(int)b;
}

u32 ge_light_table(u32 *out, const u32 *normals, u32 n) {
    update_lights();
    if (!single_light() || !n) return 0;
    sLight.run[0].alpha = ge.alpha;
    light_run(out, normals, n, &sLight.run[0]);
    return n;
}

/* --- for gfx3d_run.c ------------------------------------------------------------------------------ */

static LightRun sRun __attribute__((aligned(32)));
static Mat4 sRunColors;         /* its colours as the matrix of light_table */
static bool sRunDirty;

bool ge_simple_light(u32 enabled) { return enabled && !(enabled & (enabled - 1)) && !sLight.shininess[0]; }
u32 ge_light_color(u32 enabled) { return sLight.color_word[__builtin_ctz(enabled)]; }

void ge_light_colors(LightColors *c, u32 dif_amb, u32 spe_emi, u32 enabled) {
    const float *k = sLight.color[__builtin_ctz(enabled)];
    float dif[3], amb[3], spe[3], emi[3];
    split15(dif, dif_amb, 255.0f / 31.0f);
    split15(amb, dif_amb >> 16, 255.0f / 31.0f);
    split15(spe, spe_emi, 255.0f / 31.0f);
    split15(emi, spe_emi >> 16, 255.0f / 31.0f);
    for (int i = 0; i < 3; i++) {
        c->base[i] = emi[i] + amb[i] * k[i] - 0.5f;
        c->dif[i] = dif[i] * 0.5f * k[i];
        c->spe[i] = spe[i] * k[i];
    }
    c->table = spe_emi & 0x8000 ? sLight.shininess : NULL;
}

void ge_root_light(float out[2][4], u32 enabled) {
    light_vectors(out[0], ge.vec[0], sLight.dir[__builtin_ctz(enabled)][0]);
}

void ge_run_colors(const LightColors *c, u32 alpha) {
    memcpy(sRun.base, c, sizeof *c);
    sRun.alpha = alpha;
    sRunDirty = true;
}

void ge_run_vectors(const float vec[3][4], const float light[2][4]) {
    if (vec) light_vectors(sRun.obj, vec[0], light[0]);
    else memcpy(sRun.obj, light, 32);
}

void ge_light_run(u32 *out, const u32 *normals, u32 n) {
    if (n < 6 || !sRun.table) { light_run(out, normals, n, &sRun); return; }
    if (sRunDirty) {
        sRunDirty = false;
        for (int i = 0; i < 3; i++) {
            sRunColors[0][i] = sRun.dif[i];
            sRunColors[1][i] = sRun.spe[i] * (1.0f / 255.0f);
            sRunColors[2][i] = sRun.base[i];
        }
    }
    mtx_use(sRunColors);
    light_table(out, normals, n, &sRun);
    mtx_use(ge.clip);
}

void ge_begin_list(void) {
    own_matrices();
    if (ge.view_dirty) update_view();
}

static Mat4 sRootPos, sRootVec;
static bool sInNode;

void ge_enter_node(s32 level, const float *pos, const float *vec) {
    Mat4 *p = level < 0 ? &ge.pos : &sStack[level].pos, *v = level < 0 ? &ge.vec : &sStack[level].vec;
    if (!sInNode) { mtx_copy(sRootPos, ge.pos); mtx_copy(sRootVec, ge.vec); sInNode = true; }
    if (level >= 0) sStack[level].clip_serial = sStack[level].light_serial = 0;
    if (!pos) { mtx_copy(*p, sRootPos); mtx_copy(*v, sRootVec); }
    else {
        static Mat4 turn;
        memcpy(turn, vec, 48);
        turn[3][0] = turn[3][1] = turn[3][2] = 0.0f; turn[3][3] = 1.0f;
        mtx_mul(*p, (float (*)[4])pos, sRootPos);
        mtx_mul(*v, turn, sRootVec);
    }
    ge.clip_dirty = ge.light_dirty = true;
}

void ge_leave_node(void) {
    ge.level = -1;
    mtx_copy(ge.pos, sRootPos);
    mtx_copy(ge.vec, sRootVec);
    sInNode = false;
    ge.clip_dirty = ge.light_dirty = true;
}

void ge_set_tex(const u32 *m) {
    if (m) mtx_read(ge.tex, m, 4, 4);
    else if (!sTexIdentity) mtx_identity(ge.tex);
    sTexIdentity = !m;
    ge.uv_dirty = true;
}

bool ge_tex_identity(void) {
    if (sTexIdentity) return true;
    const float *t = ge.tex[0];
    for (int i = 0; i < 16; i++) if (t[i] != (i % 5 ? 0.0f : 1.0f)) return false;
    return sTexIdentity = true;
}

void ge_get_material(u32 *dif_amb, u32 *spe_emi) { *dif_amb = sLight.dif_amb; *spe_emi = sLight.spe_emi; }
u32 ge_rgb15(u32 c) { return rgb15(c); }

static void set_diffuse(u32 c) {
    if (sLight.dif_amb == c) return;
    sLight.dif_amb = c;
    sLight.colors_dirty = true;
}

static void set_specular(u32 c) {
    if (sLight.spe_emi == c) return;
    sLight.spe_emi = c;
    sLight.colors_dirty = true;
}

void ge_set_material(u32 dif_amb, u32 spe_emi) { set_diffuse(dif_amb); set_specular(spe_emi); }

/* --- commands ------------------------------------------------------------------------------------- */

static inline void vertex(void) {
    if (ge.prim < 0) return;
    if (ge.clip_dirty) ge_load_clip();
    gfx3d_imm_vertex();
}

static inline s16 step10(s16 v, u32 d) { return (s16)(v + ((s32)(d << 22) >> 22)); }

void ge_exec(u32 op, const u32 *p) {
    static Mat4 m;
    float f[3];

    switch (op) {
    case 0x10: ge.mode = p[0] & 3; break;
    case 0x11: mtx_push(); break;
    case 0x12: mtx_pop((s32)(p[0] << 26) >> 26); break;
    case 0x13: mtx_store(p[0] & 31); break;
    case 0x14: ge_restore(p[0] & 31); break;
    case 0x15: mtx_identity(m); mtx_load(m); break;
    case 0x16: mtx_read(m, p, 4, 4); mtx_load(m); break;
    case 0x17: mtx_read(m, p, 4, 3); mtx_load(m); break;
    case 0x18: mtx_read(m, p, 4, 4); mtx_mult(m); break;
    case 0x19: mtx_read(m, p, 4, 3); mtx_mult(m); break;
    case 0x1a: mtx_read(m, p, 3, 3); mtx_mult(m); break;
    case 0x1b:      /* scale: never applied to the direction matrix */
        for (int i = 0; i < 3; i++) f[i] = (float)(s32)p[i] * FX;
        row_scale(*current_matrix(), f);
        mtx_changed();
        break;
    case 0x1c:
        for (int i = 0; i < 3; i++) f[i] = (float)(s32)p[i] * FX;
        row_translate(*current_matrix(), f);
        if (ge.mode == 2) row_translate(ge.vec, f);
        mtx_changed();
        break;

    case 0x20: ge.color = rgb15(p[0]); break;
    case 0x21: ge.normal = p[0]; ge.color = ge_light(p[0]); break;
    case 0x22: ge.s = (s16)p[0]; ge.t = (s16)(p[0] >> 16); break;
    case 0x23: ge.vx = (s16)p[0]; ge.vy = (s16)(p[0] >> 16); ge.vz = (s16)p[1]; vertex(); break;
    case 0x24:
        ge.vx = (s16)(p[0] << 6);
        ge.vy = (s16)((p[0] >> 10) << 6);
        ge.vz = (s16)((p[0] >> 20) << 6);
        vertex();
        break;
    case 0x25: ge.vx = (s16)p[0]; ge.vy = (s16)(p[0] >> 16); vertex(); break;
    case 0x26: ge.vx = (s16)p[0]; ge.vz = (s16)(p[0] >> 16); vertex(); break;
    case 0x27: ge.vy = (s16)p[0]; ge.vz = (s16)(p[0] >> 16); vertex(); break;
    case 0x28:
        ge.vx = step10(ge.vx, p[0]);
        ge.vy = step10(ge.vy, p[0] >> 10);
        ge.vz = step10(ge.vz, p[0] >> 20);
        vertex();
        break;

    case 0x29: ge.attr_next = p[0]; break;
    case 0x2a:
        if (ge.teximage != p[0]) { ge.teximage = p[0]; ge.hdr_dirty = ge.uv_dirty = true; }
        break;
    case 0x2b:
        if (ge.pltt != (p[0] & 0x1fff)) { ge.pltt = p[0] & 0x1fff; ge.hdr_dirty = true; }
        break;

    case 0x30:
        if (p[0] & 0x8000) ge.color = rgb15(p[0]);
        set_diffuse(p[0]);
        break;
    case 0x31: set_specular(p[0]); break;
    case 0x32: {
        float (*d)[4] = sLight.dir[p[0] >> 30], l[3];
        float x = sext10(p[0]), y = sext10(p[0] >> 10), z = sext10(p[0] >> 20);
        own_matrices();
        for (int c = 0; c < 3; c++) l[c] = x * ge.vec[0][c] + y * ge.vec[1][c] + z * ge.vec[2][c];
        d[0][0] = l[0] * NORMAL_SCALE; d[0][1] = l[1] * NORMAL_SCALE; d[0][2] = l[2] * NORMAL_SCALE;
        /* Half way between the light and the line of sight, with length 1: at half the sum the
         * highlight would fade as the light moves away from the eye. */
        l[2] -= 1.0f;
        float len = l[0] * l[0] + l[1] * l[1] + l[2] * l[2];
        len = len > 1e-6f ? NORMAL_SCALE * frsqrt(len) : 0.0f;
        d[1][0] = l[0] * len; d[1][1] = l[1] * len; d[1][2] = l[2] * len;
        light_changed();
        break;
    }
    case 0x33:
        if (sLight.color_word[p[0] >> 30] == p[0]) break;
        sLight.color_word[p[0] >> 30] = p[0];
        split15(sLight.color[p[0] >> 30], p[0], 1.0f / 31.0f);
        sLight.colors_dirty = true;
        break;
    case 0x34:
        memcpy(sLight.shininess, p, sizeof sLight.shininess);
        gfx3d_hdr_serial++;     /* gfx3d_run.c looks at the table only with each new header */
        break;

    case 0x40: gfx3d_imm_begin(p[0] & 3); break;
    case 0x41: gfx3d_imm_end(); break;
    case 0x50: R32(0x540) = 0x80000000u | (p[0] & 3); break;
    case 0x60:
        R32(0x580) = p[0];
        memcpy(ge.vp, p, 4);
        ge.view_dirty = ge.clip_dirty = true;
        break;
    case 0x70: R32(0x600) |= 2; break;      /* BOX_TEST: always reported as visible */
    default: break;                         /* NOP, POS_TEST and VEC_TEST have no user */
    }
}

void ge_run(u32 cmds, const u32 *p, const u32 *end) {
    for (;;) {
        for (; cmds; cmds >>= 8) {
            u32 op = cmds & 0xff, n = ge_param_count[op];
            if (p + n > end) return;
            if (op) ge_exec(op, p);
            p += n;
        }
        if (p >= end) return;
        cmds = *p++;
    }
}

/* Writes to the command ports 0x04000400-0x040005ff. 0x400-0x43f takes packed command words and
 * their parameters, the others one parameter of the command that belongs to the address. */
void dc_ge_write(unsigned long addr, unsigned long value) {
    static u32 fifo_cmds, fifo_n, port_op, port_n;
    static u32 fifo_p[32], port_p[32];
    u32 a = addr & 0x1ff;

    if (a >= 0x40) {
        u32 op = a >> 2;                    /* 0x440 is command 0x10, and so on */
        if (op != port_op) { port_op = op; port_n = 0; }
        port_p[port_n++] = value;
        if (port_n >= ge_param_count[op]) { port_n = 0; ge_exec(op, port_p); }
        return;
    }
    if (!fifo_cmds) {
        fifo_cmds = value;
        fifo_n = 0;
    } else {
        fifo_p[fifo_n++] = value;
        if (fifo_n < ge_param_count[fifo_cmds & 0xff]) return;
        ge_exec(fifo_cmds & 0xff, fifo_p);
        fifo_n = 0;
        fifo_cmds >>= 8;
    }
    while (fifo_cmds && !ge_param_count[fifo_cmds & 0xff]) {
        if (fifo_cmds & 0xff) ge_exec(fifo_cmds & 0xff, NULL);
        fifo_cmds >>= 8;
    }
}

/* RAM_COUNT: polygons and vertices of this frame, read by the game at the end of it. */
void ge_update_counters(void) {
    R16(0x604) = ge.poly_count > 0xffff ? 0xffff : ge.poly_count;
    R16(0x606) = ge.vtx_count > 0xffff ? 0xffff : ge.vtx_count;
}

/* --- frame ------------------------------------------------------------------------------------------ */

void gfx3d_init(void) {
    static bool done;
    if (done) return;
    done = true;
    mtx_identity(ge.pos);
    mtx_identity(ge.vec);
    mtx_identity(ge.proj);
    mtx_identity(ge.tex);
    for (int i = 0; i < 32; i++) { mtx_identity(sStack[i].pos); mtx_identity(sStack[i].vec); }
    ge.level = -1;
    sLight.serial = 1;
    mtx_identity(sProjStack);
    mtx_identity(sTexStack);
    sLight.colors_dirty = true;
    ge.prim = -1;
    ge.vp[2] = 255;
    ge.vp[3] = 191;
    ge.attr_next = ge.attr = 0x001f0080;
    ge.color = 0xffffff;
    ge.uv_dirty = ge.hdr_dirty = ge.light_dirty = true;
    gfx3d_set_viewport(0, 0, 640, 480);
    gfx3d_tex_init();
}

void gfx3d_frame_begin(void) {
    ge.poly_count = ge.vtx_count = 0;
    ge.hdr_dirty = true;
    gfx3d_tex_frame_begin();
    gfx3d_draw_frame_begin();
}

void gfx3d_frame_end(void) {
    if (ge.prim >= 0) gfx3d_imm_end();
    R32(0x604) = 0;
}
